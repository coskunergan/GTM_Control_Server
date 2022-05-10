/*
    GTM Hob Control

    Created on: May 30, 2021

    Author: Coskun ERGAN

    V1.1

    // AP IP = 192.168.4.1
*/
#ifdef ESP32

#include <AsyncTCP.h>
#include <HTTPClient.h>
#include <esp_task_wdt.h>

#elif defined(ESP8266)

#include <ESPAsyncTCP.h>
#include <ESP8266HTTPClient.h>

#endif

#include <ESPAsyncWebServer.h>

#include <EEPROM.h>
//#include <ESP8266mDNS.h>

#include <Wire.h>
#include "typedef.h"

#ifdef ESP32
#define LED_BUILTIN  3
#endif

//#define DEVICE_TYPE "iot"
//#define DEVICE_TYPE "test"
#define DEVICE_TYPE "i6s02b"
//#define DEVICE_TYPE "i6s09b"

//Variables
int i = 0;
int statusCode;
int LedState = 0;
const char *ssid = "text";
const char *passphrase = "text";
String st;
String content;
const char *PARAM_INPUT_1 = "state";
const char *PARAM_INPUT_2 = "value";

String StrSliderValue1 = "0";
String StrSliderValue2 = "0";
String StrSliderValue3 = "0";
String StrSliderValue4 = "0";

String wifiMacString;
String wifiLocalIPString;

unsigned long lastTime = 0;

#define LOCAL_IP_SAVE_PERIOD 5000
//20 seconds WDT
#define WDT_TIMEOUT 20

//Function Decalration
bool testWifi(void);
void launchWeb(void);
void setupAP(void);

// Create AsyncWebServer object on port 80
AsyncWebServer server(80);

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>GTM Hob Control V1.1</title>
  <style>
    html {font-family: Arial; display: inline-block; text-align: center;}
    h2 {font-size: 1.4rem;}
    p {font-size: 1.2rem;}
    body {max-width: 600px; margin:0px auto; padding-bottom: 25px;}
    .switch {position: relative; display: inline-block; width: 120px; height: 68px} 
    .switch input {display: none}
    .slider {position: absolute; top: 0; left: 0; right: 0; bottom: 0; background-color: #ccc; border-radius: 34px}
    .slider:before {position: absolute; content: ""; height: 52px; width: 52px; left: 8px; bottom: 8px; background-color: #fff; -webkit-transition: .4s; transition: .4s; border-radius: 68px}
    input:checked+.slider {background-color: #2196F3}
    input:checked+.slider:before {-webkit-transform: translateX(52px); -ms-transform: translateX(52px); transform: translateX(52px)}
    .slider2 { -webkit-appearance: none; margin: 5px; width: 300px; height: 20px; background: #ccc;
      outline: none; -webkit-transition: .2s; transition: opacity .2s;}
    .slider2::-webkit-slider-thumb {-webkit-appearance: none; appearance: none; width: 30px; height: 30px; background: #2f4468; cursor: pointer;}
    .slider2::-moz-range-thumb { width: 30px; height: 30px; background: #2f4468; cursor: pointer; } 
  </style>
</head>
<body>
  <h2>GTM Hob Control V1.1</h2>
  <p>Zone 1 Level <span id="ZoneLevel1">%SLIDERVALUE1%</span> </p>
  <p><input type="range" onmousedown="selectZone('1');" ontouchstart="selectZone('1');" onmouseup="selectZone('1');" ontouchend="selectZone('1');" oninput="updateSlider1(this)" id="innerSlider1" min="0" max="10" value="%SLIDERVALUE1%" step="1" class="slider2"></p>  
  <p>Zone 2 Level <span id="ZoneLevel2">%SLIDERVALUE2%</span> </p>
  <p><input type="range" onmousedown="selectZone('2');" ontouchstart="selectZone('2');" onmouseup="selectZone('2');" ontouchend="selectZone('2');" oninput="updateSlider2(this)" id="innerSlider2" min="0" max="10" value="%SLIDERVALUE2%" step="1" class="slider2"></p>  
  <p>Zone 3 Level <span id="ZoneLevel3">%SLIDERVALUE3%</span> </p>
  <p><input type="range" onmousedown="selectZone('3');" ontouchstart="selectZone('3');" onmouseup="selectZone('3');" ontouchend="selectZone('3');" oninput="updateSlider3(this)" id="innerSlider3" min="0" max="10" value="%SLIDERVALUE3%" step="1" class="slider2"></p>  
  <p>Zone 4 Level <span id="ZoneLevel4">%SLIDERVALUE4%</span> </p>
  <p><input type="range" onmousedown="selectZone('4');" ontouchstart="selectZone('4');" onmouseup="selectZone('4');" ontouchend="selectZone('4');" oninput="updateSlider4(this)" id="innerSlider4" min="0" max="10" value="%SLIDERVALUE4%" step="1" class="slider2"></p>  
  <p>Power On/Off</p>
  <p>%BUTTONPLACEHOLDER%&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</p>
<script>
function toggleCheckbox(element) {
  var xhr = new XMLHttpRequest();
  if(element.checked)
  { 
    xhr.open("GET", "/update?state=1", true); xhr.send();
  }
  else
  {    
    xhr.open("GET", "/update?state=0", true); xhr.send();
     document.getElementById("ZoneLevel1").innerHTML = "0";
     document.getElementById("innerSlider1").value ="0";
     document.getElementById("ZoneLevel2").innerHTML = "0";
     document.getElementById("innerSlider2").value ="0";
     document.getElementById("ZoneLevel3").innerHTML = "0";
     document.getElementById("innerSlider3").value ="0";
     document.getElementById("ZoneLevel4").innerHTML = "0";
     document.getElementById("innerSlider4").value ="0";
  }
}
function selectZone(x) {
     var xhr = new XMLHttpRequest();
     xhr.open("GET", "/select?value=" + x, true);
     xhr.send();
}
function updateSlider1(element) {
  var sliderValue = document.getElementById("innerSlider1").value;
  if(document.getElementById("output").checked == false)
  {
     document.getElementById("ZoneLevel1").innerHTML = "0";
     document.getElementById("innerSlider1").value ="0";
  }
  else
  {
    if(sliderValue == "10")
    {
      document.getElementById("ZoneLevel1").innerHTML = "P";  
    }
    else
    {
      document.getElementById("ZoneLevel1").innerHTML = sliderValue;
    }
  }
  var xhr = new XMLHttpRequest();
  xhr.open("GET", "/slider1?value="+sliderValue, true);
  xhr.send();
}
function updateSlider2(element) {
  var sliderValue = document.getElementById("innerSlider2").value;
  if(document.getElementById("output").checked == false)
  {
     document.getElementById("ZoneLevel2").innerHTML = "0";
     document.getElementById("innerSlider2").value ="0";
  }
  else
  {
    if(sliderValue == "10")
    {
      document.getElementById("ZoneLevel2").innerHTML = "P";  
    }
    else
    {
      document.getElementById("ZoneLevel2").innerHTML = sliderValue;
    }
  }
  var xhr = new XMLHttpRequest();
  xhr.open("GET", "/slider2?value="+sliderValue, true);
  xhr.send();
}
function updateSlider3(element) {
  var sliderValue = document.getElementById("innerSlider3").value;
  if(document.getElementById("output").checked == false)
  {
     document.getElementById("ZoneLevel3").innerHTML = "0";
     document.getElementById("innerSlider3").value ="0";
  }
  else
  {
    if(sliderValue == "10")
    {
      document.getElementById("ZoneLevel3").innerHTML = "P";  
    }
    else
    {
      document.getElementById("ZoneLevel3").innerHTML = sliderValue;
    }
  }
  var xhr = new XMLHttpRequest();
  xhr.open("GET", "/slider3?value="+sliderValue, true);
  xhr.send();
}
function updateSlider4(element) {
  var sliderValue = document.getElementById("innerSlider4").value;
  if(document.getElementById("output").checked == false)
  {
     document.getElementById("ZoneLevel4").innerHTML = "0";
     document.getElementById("innerSlider4").value ="0";
  }
  else
  {
    if(sliderValue == "10")
    {
      document.getElementById("ZoneLevel4").innerHTML = "P";  
    }
    else
    {
      document.getElementById("ZoneLevel4").innerHTML = sliderValue;
    }
  }
  var xhr = new XMLHttpRequest();
  xhr.open("GET", "/slider4?value="+sliderValue, true);
  xhr.send();
}
</script>
</body>
</html>
)rawliteral";
/*****************************************************************/
String processor(const String& var){
  //Serial.println(var);
  if(var == "BUTTONPLACEHOLDER"){
    String buttons = "";
    String outputStateValue = outputState();
    buttons+= "<p><label class=\"switch\"><input type=\"checkbox\" onchange=\"toggleCheckbox(this)\" id=\"output\" " + outputStateValue + "><span class=\"slider\"></span></label></p>";
    return buttons;
  }
  else if(var == "SLIDERVALUE1"){
    return StrSliderValue1;  
  }
  else if(var == "SLIDERVALUE2"){
    return StrSliderValue2;
  }  
  else if(var == "SLIDERVALUE3"){
    return StrSliderValue3;
  }
  else if(var == "SLIDERVALUE4"){
    return StrSliderValue4;
  }
  return String();
}
/*****************************************************************/
String outputState()
{
  if(LedState){
    return "checked";
  }
  else {
    return "";
  }
  return "";
}
/*****************************************************************/
void setup()
{  
#ifdef ESP32  
  esp_task_wdt_init(WDT_TIMEOUT, true); //enable panic so ESP32 restarts
  esp_task_wdt_add(NULL); //add current thread to WDT watch
#else     
   ESP.wdtDisable(); // 6 sec
   ESP.wdtFeed();
#endif  
    
  Serial.begin(115200); //Initialising if(DEBUG)Serial Monitor
  Serial.println();
  Serial.println("Disconnecting previously connected WiFi");
  WiFi.disconnect();
  EEPROM.begin(512); //Initialasing EEPROM
  delay(10);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.println();
  Serial.println();
  Serial.println("Startup");

  //---------------------------------------- Read EEPROM for SSID and pass
  Serial.println("Reading EEPROM ssid");

  String esid;
  for (int i = 0; i < 32; ++i)
  {
    esid += char(EEPROM.read(i));
  }
  Serial.println();
  Serial.print("SSID: ");
  Serial.println(esid);
  Serial.println("Reading EEPROM pass");

  String epass = "";
  for (int i = 32; i < 96; ++i)
  {
    epass += char(EEPROM.read(i));
  }
  Serial.print("PASS: ");
  Serial.println(epass);
  //epass="";

  //if(!WiFi.config(local_IP,gateway,subnet,primaryDNS,secondaryDNS))
  //{
  //  Serial.println("STA Failed!!!");
  //}

  WiFi.begin(esid.c_str(), epass.c_str());
  if (testWifi())
  {
    Serial.println("Succesfully Connected!!!");
    //return;
  }
  else
  {
    Serial.println("Turning the HotSpot On");
    launchWeb();
    setupAP();// Setup HotSpot
  }

  Serial.println();
  Serial.println("Waiting.");

  while ((WiFi.status() != WL_CONNECTED))
  {
    static int count = 0;
        
    Serial.print(".");
    delay(100);
    if(++count < 1800) // 3 dk
    {
#ifdef ESP32
    esp_task_wdt_reset();
#else          
    ESP.wdtFeed();
#endif     
    }
  }

   Serial.println(WiFi.localIP());

  // if (!MDNS.begin("gtm")) {             // Start the mDNS responder for esp8266.local
  //   Serial.println("Error setting up MDNS responder!");
  // }
  // Serial.println("mDNS responder started"); 
  
  // Add service to MDNS-SD
  // MDNS.addService("http", "tcp", 80);  
  
  // Route for root / web page
  server.on("/", HTTP_GET, [](AsyncWebServerRequest * request) {
    request->send_P(200, "text/html", index_html, processor);
  });

  // Send a GET request to <ESP_IP>/update?state=<inputMessage>
  server.on("/update", HTTP_GET, [] (AsyncWebServerRequest * request) {
    String inputMessage;
    // GET input1 value on <ESP_IP>/update?state=<inputMessage>
    if (request->hasParam(PARAM_INPUT_1)) {
      inputMessage = request->getParam(PARAM_INPUT_1)->value();
      //digitalWrite(output,inputMessage.toInt());
      LedState=inputMessage.toInt();
    }
    else {
      inputMessage = "No message sent";
    }
    Serial.print("PW:");
    Serial.println(inputMessage);
    request->send(200, "text/plain", "OK");
  });
  server.on("/slider1", HTTP_GET, [] (AsyncWebServerRequest * request) {
    String inputMessage;
    if (request->hasParam(PARAM_INPUT_2)) {
      inputMessage = request->getParam(PARAM_INPUT_2)->value();
      StrSliderValue1 = inputMessage;
      Send_Slider(inputMessage.toInt());
    }
    else {
      inputMessage = "No message sent";
    }
    if(LedState)
    {
      Serial.print("Z1:");
      Serial.println(inputMessage);
    }
    request->send(200, "text/plain", "OK");
  });
  server.on("/slider2", HTTP_GET, [] (AsyncWebServerRequest * request) {
    String inputMessage;
    if (request->hasParam(PARAM_INPUT_2)) {
      inputMessage = request->getParam(PARAM_INPUT_2)->value();
      StrSliderValue2 = inputMessage;
      Send_Slider(inputMessage.toInt());
    }
    else {
      inputMessage = "No message sent";
    }
    if(LedState)
    {
      Serial.print("Z2:");
      Serial.println(inputMessage);
    }
    request->send(200, "text/plain", "OK");
  });  
  server.on("/slider3", HTTP_GET, [] (AsyncWebServerRequest * request) {
    String inputMessage;
    if (request->hasParam(PARAM_INPUT_2)) {
      inputMessage = request->getParam(PARAM_INPUT_2)->value();
      StrSliderValue3 = inputMessage;
      Send_Slider(inputMessage.toInt());
    }
    else {
      inputMessage = "No message sent";
    }
    if(LedState)
    {
      Serial.print("Z3:");
      Serial.println(inputMessage);
    }
    request->send(200, "text/plain", "OK");
  });
      server.on("/slider4", HTTP_GET, [] (AsyncWebServerRequest * request) {
    String inputMessage;
    if (request->hasParam(PARAM_INPUT_2)) {
      inputMessage = request->getParam(PARAM_INPUT_2)->value();
      StrSliderValue4 = inputMessage;
      Send_Slider(inputMessage.toInt());
    }
    else {
      inputMessage = "No message sent";
    }
    if(LedState)
    {
      Serial.print("Z4:");
      Serial.println(inputMessage);
    }
    request->send(200, "text/plain", "OK");
  });
  server.begin();
  //-------------------------------------
   server.on("/select", HTTP_GET, [] (AsyncWebServerRequest * request) {
    String inputMessage;
    if (request->hasParam(PARAM_INPUT_2)) {
      inputMessage = request->getParam(PARAM_INPUT_2)->value();
      Send_SelectZone(inputMessage.toInt());       
    }
    else {
      inputMessage = "No message sent";
    }
    request->send(200, "text/plain", "OK");
  });
  //-------------------------------------
  wifiMacString = WiFi.macAddress();   

  //------------------------------------
  I2C_Setup();
}
/**************************************************************************/
void loop() {
  static bool ip_send_status = false;
  static int LastLedState = 0;
  //-----I2C------------------------------------
    I2C_Procces();
  //-----------------------------------------
    //MDNS.update();
  if ((WiFi.status() == WL_CONNECTED))
  {
    if (LedState)
    {
      digitalWrite(LED_BUILTIN, LOW);
    }
    else
    {
      digitalWrite(LED_BUILTIN, HIGH);
      StrSliderValue1 = "0";
      StrSliderValue2 = "0";
      StrSliderValue3 = "0";
      StrSliderValue4 = "0";      
    }
    if(LedState != LastLedState)
    {
      LastLedState = LedState;
      if(LedState)
      {
        Send_PowerOn();
      }
      else
      {
        Send_PowerOff();
      }
    }
  }
  //----------------------------------------------------
  // POST LOCAL IP 
  //----------------------------------------------------
  if ((millis() - lastTime) > LOCAL_IP_SAVE_PERIOD) {
    //Check WiFi connection status
    if(WiFi.status()== WL_CONNECTED)
    {      
      if(wifiLocalIPString != ip2Str(WiFi.localIP()))
      {
        wifiLocalIPString = ip2Str(WiFi.localIP()); 
        WiFiClient client;
        HTTPClient http;

        String serverPath = "http://gtmeu.com.tr/loader.php?ip=" + wifiLocalIPString + "&device=" + DEVICE_TYPE + "&mac=" + wifiMacString;
        
        // Your Domain name with URL path or IP address with path
        http.begin(client, serverPath.c_str());
        
        // Send HTTP GET request
        int httpResponseCode = http.GET();
        
        if (httpResponseCode>0) {
          ip_send_status=true;
#ifdef ESP32
          esp_task_wdt_reset();
#else          
          ESP.wdtFeed();
#endif               
          Serial.print("HTTP Response code: ");
          Serial.println(httpResponseCode);
          String payload = http.getString();
          Serial.println(payload);
          Serial.println(serverPath);          
        }
        else {
          ip_send_status=false;
          Serial.print("Error code: ");
          Serial.println(httpResponseCode);
        }
        http.end();
      }
      else
      {
        if(ip_send_status == true)
        {               
#ifdef ESP32
          esp_task_wdt_reset();
#else          
          ESP.wdtFeed();
#endif          
        }
        //Serial.println("Local ip does not changed.");  
      }
    }
    else {
      Serial.println("WiFi Disconnected");
    }
    lastTime = millis();
  }
}
/*****************************************************************/
String ip2Str(IPAddress ip)
{
  String s="";
  for (int i=0; i<4; i++) {
    s += i  ? "." + String(ip[i]) : String(ip[i]);
  }
  return s;
}
/*****************************************************************/
bool testWifi(void)
{
  int c = 0;
  Serial.println("Waiting for Wifi to connect");
  while ( c < 20 ) {
    if (WiFi.status() == WL_CONNECTED)
    {
      return true;
    }
    delay(500);
    Serial.print("*");
    c++;
#ifdef ESP32
    esp_task_wdt_reset();
#else          
    ESP.wdtFeed();
#endif      
  }
  Serial.println("");
  Serial.println("Connect timed out, opening AP");
  return false;
}
/*****************************************************************/
void launchWeb()
{
  Serial.println("");
  if (WiFi.status() == WL_CONNECTED)
    Serial.println("WiFi connected");
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());
  Serial.print("SoftAP IP: ");
  Serial.println(WiFi.softAPIP());
  createWebServer();
  // Start the server
  server.begin();
  Serial.println("Server started");
}
/*****************************************************************/
void setupAP(void)
{
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);
  int n = WiFi.scanNetworks();
  Serial.println("scan done");
  if (n == 0)
    Serial.println("no networks found");
  else
  {
    Serial.print(n);
    Serial.println(" networks found");
    for (int i = 0; i < n; ++i)
    {
      // Print SSID and RSSI for each network found
      Serial.print(i + 1);
      Serial.print(": ");
      Serial.print(WiFi.SSID(i));
      Serial.print(" (");
      Serial.print(WiFi.RSSI(i));
      Serial.print(")");
      //Serial.println((WiFi.encryptionType(i) == ENC_TYPE_NONE) ? " " : "*");
      Serial.print(" ");
      delay(10);
    }
  }
  Serial.println("");
  st = "<ol>";
  for (int i = 0; i < n; ++i)
  {
    // Print SSID and RSSI for each network found
    st += "<li>";
    st += WiFi.SSID(i);
    st += " (";
    st += WiFi.RSSI(i);

    st += ")";
    //st += (WiFi.encryptionType(i) == ENC_TYPE_NONE) ? " " : "*";
    st += " ";
    st += "</li>";
  }
  st += "</ol>";
  delay(100);
  WiFi.softAP("GTM_Smart_Hob", "");
  Serial.println("softap");
  launchWeb();
  Serial.println("over");
}
/*****************************************************************/
void createWebServer()
{
  {
    server.on("/", [](AsyncWebServerRequest * request) {

      IPAddress ip = WiFi.softAPIP();
      String ipStr = String(ip[0]) + '.' + String(ip[1]) + '.' + String(ip[2]) + '.' + String(ip[3]);
      content = "<!DOCTYPE HTML>\r\n<html>Hello from GTM Server at ";
      content += "<form action=\"/scan\" method=\"POST\"><input type=\"submit\" value=\"scan\"></form>";
      content += ipStr;
      content += "<p>";
      content += st;
      content += "</p><form method='get' action='setting'><label>SSID: </label><input name='ssid' length=32><input name='pass' length=64><input type='submit'></form>";
      content += "</html>";
      request->send(200, "text/html", content);
    });
    server.on("/scan", [](AsyncWebServerRequest * request) {
      //setupAP();
      IPAddress ip = WiFi.softAPIP();
      String ipStr = String(ip[0]) + '.' + String(ip[1]) + '.' + String(ip[2]) + '.' + String(ip[3]);

      content = "<!DOCTYPE HTML>\r\n<html>go back";
      request->send(200, "text/html", content);
    });

    server.on("/setting", [](AsyncWebServerRequest * request) {
      String qsid = request->getParam("ssid")->value();
      String qpass = request->getParam("pass")->value();
      if (qsid.length() > 0 && qpass.length() > 0) {
        Serial.println("clearing eeprom");
        for (int i = 0; i < 96; ++i) {
          EEPROM.write(i, 0);
        }
        Serial.println(qsid);
        Serial.println("");
        Serial.println(qpass);
        Serial.println("");

        Serial.println("writing eeprom ssid:");
        for (int i = 0; i < qsid.length(); ++i)
        {
          EEPROM.write(i, qsid[i]);
          Serial.print("Wrote: ");
          Serial.println(qsid[i]);
        }
        Serial.println("writing eeprom pass:");
        for (int i = 0; i < qpass.length(); ++i)
        {
          EEPROM.write(32 + i, qpass[i]);
          Serial.print("Wrote: ");
          Serial.println(qpass[i]);
        }
        EEPROM.commit();

        content = "{\"Success\":\"saved to eeprom... reset to boot into new wifi\"}";
        statusCode = 200;

        ESP.restart();

      } else {
        content = "{\"Error\":\"404 not found\"}";
        statusCode = 404;
        Serial.println("Sending 404");
      }
      //request->sendHeader("Access-Control-Allow-Origin", "*");
      request->send(statusCode, "application/json", content);
    });
  }
}
/*****************************************************************/
/*****************************************************************/
/*****************************************************************/
