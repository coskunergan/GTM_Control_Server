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
#include "iot_com.h"
#include <Wire.h>

#include "esp32_ws_lib.h"

#ifdef ESP32
#define LED_BUILTIN  3
#define WS_DATA_PIN  4
#define D1 1
#define D2 2
#endif

//#define DEVICE_TYPE "iot"
//#define DEVICE_TYPE "test"
//#define DEVICE_TYPE "i6s02b"
//#define DEVICE_TYPE "i6s09b"
#define DEVICE_TYPE "i7i02b"

Iot_Com Iot_Com(0x60, D1, D2);

WsLed_Control WsLed_Control(WS_DATA_PIN);

//Variables
int i = 0;
int statusCode;
bool ToggleButtonState;
const char *ssid = "text";
const char *passphrase = "text";
String st;
String content;
const char *PARAM_INPUT_1 = "state";
const char *PARAM_INPUT_2 = "value";

String StrSliderValue[IOT_NUMBER_OF_ZONE];
String StrZoneDisplayValue[IOT_NUMBER_OF_ZONE];
String wifiMacString;
String wifiLocalIPString;

unsigned long TimeMemory1 = 0;
unsigned long TimeMemory2 = 0;
unsigned long TimeMemory3 = 500;

Colors_t select_color = RED;

#define LOCAL_IP_SAVE_PERIOD 5000
#define STRING_PROCCES_PERIOD 100

//20 seconds WDT
#define WDT_TIMEOUT 20
bool wdt_pass_status = false;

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
  <meta http-equiv='refresh' content='30'>
  <title>GTM Hob Control V1.2</title>
  <style>
    html {font-family: Arial; display: inline-block; text-align: center;}
    h2 {font-size: 1.4rem;}
    p {font-size: 1.2rem;}
    body {max-width: 600px; margin:0px auto; padding-bottom: 25px;}
    .button {
        padding: 10px 20px;
        font-size: 24px;
        text-align: center;
        outline: none;
        color: #fff;
        background-color: #2f4468;
        border: none;
        border-radius: 5px;
        box-shadow: 0 6px #999;
        cursor: pointer;
        -webkit-touch-callout: none;
        -webkit-user-select: none;
        -khtml-user-select: none;
        -moz-user-select: none;
        -ms-user-select: none;
        user-select: none;
        -webkit-tap-highlight-color: rgba(0,0,0,0);
      }  
    .button:hover {background-color: #1f2e45}
    .button:active {
        background-color: #1f2e45;
        box-shadow: 0 4px #666;
        transform: translateY(2px);
      }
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
  <h2>GTM Hob Control V1.2</h2>
  <p>Zone A: <span id="ZoneLevel1">%ZONEDISPLAYVALUE1%</span> </p>
  <p><input type="range" onmousedown="selectZone('1');" ontouchstart="selectZone('1');" onmouseup="reselectZone('1');" ontouchend="reselectZone('1');" oninput="updateSlider1(this)" id="innerSlider1" min="0" max="10" value="%SLIDERVALUE1%" step="1" class="slider2"></p>  
  <p>Zone B: <span id="ZoneLevel2">%ZONEDISPLAYVALUE2%</span> </p>
  <p><input type="range" onmousedown="selectZone('2');" ontouchstart="selectZone('2');" onmouseup="reselectZone('2');" ontouchend="reselectZone('2');" oninput="updateSlider2(this)" id="innerSlider2" min="0" max="10" value="%SLIDERVALUE2%" step="1" class="slider2"></p>  
  <p>Zone C: <span id="ZoneLevel3">%ZONEDISPLAYVALUE3%</span> </p>
  <p><input type="range" onmousedown="selectZone('3');" ontouchstart="selectZone('3');" onmouseup="reselectZone('3');" ontouchend="reselectZone('3');" oninput="updateSlider3(this)" id="innerSlider3" min="0" max="10" value="%SLIDERVALUE3%" step="1" class="slider2"></p>  
  <p>Zone D: <span id="ZoneLevel4">%ZONEDISPLAYVALUE4%</span> </p>
  <p><input type="range" onmousedown="selectZone('4');" ontouchstart="selectZone('4');" onmouseup="reselectZone('4');" ontouchend="reselectZone('4');" oninput="updateSlider4(this)" id="innerSlider4" min="0" max="10" value="%SLIDERVALUE4%" step="1" class="slider2"></p>  
  <p>Power On/Off</p>
  <p>%BUTTONPLACEHOLDER%&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;</p>
  <button class="button" onmousedown="buttonCheckbox('push');" ontouchstart="buttonCheckbox('push');">RGB</button>
<script>

 function buttonCheckbox(x) {
     var xhr = new XMLHttpRequest();
     xhr.open("GET", "/" + x, true);
     xhr.send();
   }

var myInterval = setInterval(() => {
    window.location.reload()
    }, 2000);
function toggleCheckbox(element) {
  var xhr = new XMLHttpRequest(); 
    
     clearInterval(myInterval);  
     myInterval = setInterval(() => {
     window.location.reload()
     }, 2000);

  if(element.checked)
  { 
    xhr.open("GET", "/update?state=1", true); xhr.send();
     document.getElementById("ZoneLevel1").innerHTML = "Ready";
     document.getElementById("ZoneLevel2").innerHTML = "Ready";
     document.getElementById("ZoneLevel3").innerHTML = "Ready";
     document.getElementById("ZoneLevel4").innerHTML = "Ready";    
  }
  else
  {    
    xhr.open("GET", "/update?state=0", true); xhr.send();
     document.getElementById("innerSlider1").value ="0";
     document.getElementById("innerSlider2").value ="0";
     document.getElementById("innerSlider3").value ="0";
     document.getElementById("innerSlider4").value ="0";
     document.getElementById("ZoneLevel1").innerHTML = "OFF";
     document.getElementById("ZoneLevel2").innerHTML = "OFF";
     document.getElementById("ZoneLevel3").innerHTML = "OFF";
     document.getElementById("ZoneLevel4").innerHTML = "OFF";
  }
}

function selectZone(x) {
     var xhr = new XMLHttpRequest();    
     clearInterval(myInterval);    
     xhr.open("GET", "/select?value=" + x, true);     
     xhr.send();
}
function reselectZone(x) {
     var xhr = new XMLHttpRequest();    
     myInterval = setInterval(() => {
     window.location.reload()
     }, 1000);
     xhr.open("GET", "/select?value=" + x, true);
     
     xhr.send();
}
function updateSlider1(element) {
  clearInterval(myInterval);  
  var sliderValue = document.getElementById("innerSlider1").value;
  if(document.getElementById("output").checked == false)
  {
     document.getElementById("innerSlider1").value ="0";
  }
  else
  {  
    if(sliderValue == "10")
    {
      document.getElementById("ZoneLevel1").innerHTML = "Level Boost";  
    }
    else
    {
      document.getElementById("ZoneLevel1").innerHTML = "Level " + sliderValue;
    }
  }
  var xhr = new XMLHttpRequest();
  xhr.open("GET", "/slider1?value="+sliderValue, true);
  xhr.send();
}
function updateSlider2(element) {
  clearInterval(myInterval);  
  var sliderValue = document.getElementById("innerSlider2").value;
  if(document.getElementById("output").checked == false)
  {
     document.getElementById("innerSlider2").value ="0";
  }
  else
  {    
    if(sliderValue == "10")
    {
      document.getElementById("ZoneLevel2").innerHTML = "Level Boost";  
    }
    else
    {
      document.getElementById("ZoneLevel2").innerHTML = "Level " + sliderValue;
    }  
  }
  var xhr = new XMLHttpRequest();
  xhr.open("GET", "/slider2?value="+sliderValue, true);
  xhr.send();
}
function updateSlider3(element) {
  clearInterval(myInterval);  
  var sliderValue = document.getElementById("innerSlider3").value;
  if(document.getElementById("output").checked == false)
  {
     document.getElementById("innerSlider3").value ="0";
  }
  else
  {    
    if(sliderValue == "10")
    {
      document.getElementById("ZoneLevel3").innerHTML = "Level Boost";  
    }
    else
    {
      document.getElementById("ZoneLevel3").innerHTML = "Level " + sliderValue;
    }  
  }
  var xhr = new XMLHttpRequest();
  xhr.open("GET", "/slider3?value="+sliderValue, true);
  xhr.send();
}
function updateSlider4(element) {
  clearInterval(myInterval);  
  var sliderValue = document.getElementById("innerSlider4").value;
  if(document.getElementById("output").checked == false)
  {
     document.getElementById("innerSlider4").value ="0";
  }
  else
  {    
    if(sliderValue == "10")
    {
      document.getElementById("ZoneLevel4").innerHTML = "Level Boost";  
    }
    else
    {
      document.getElementById("ZoneLevel4").innerHTML = "Level " + sliderValue;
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

  if(var == "BUTTONPLACEHOLDER"){
    String buttons = "";
    String outputStateValue = outputState();
    buttons+= "<p><label class=\"switch\"><input type=\"checkbox\" onchange=\"toggleCheckbox(this)\" id=\"output\" " + outputStateValue + "><span class=\"slider\"></span></label></p>";
    return buttons;
  }
  else if(var == "SLIDERVALUE1"){
    return StrSliderValue[0];  
  }
  else if(var == "SLIDERVALUE2"){
    return StrSliderValue[1];
  }  
  else if(var == "SLIDERVALUE3"){
    return StrSliderValue[2];
  }
  else if(var == "SLIDERVALUE4"){
    return StrSliderValue[3];
  }
  else if(var == "ZONEDISPLAYVALUE1"){
    return StrZoneDisplayValue[0];
  }
  else if(var == "ZONEDISPLAYVALUE2"){
    return StrZoneDisplayValue[1];
  }
  else if(var == "ZONEDISPLAYVALUE3"){
    return StrZoneDisplayValue[2];
  }
  else if(var == "ZONEDISPLAYVALUE4"){
    return StrZoneDisplayValue[3];
  }      
  return String();
}
/*****************************************************************/
String outputState()
{
  if(ToggleButtonState){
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
  Serial.println("Startup V1.0.0");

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
      ToggleButtonState=inputMessage.toInt();
      TimeMemory3 = millis();
      if(ToggleButtonState)
      {
          Iot_Com.power_on();        
      }
      else
      {
          Iot_Com.power_off();        
      }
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
      StrSliderValue[0] = inputMessage;    
      Iot_Com.set_zone_level(ZONE_1, (Iot_Level_t)inputMessage.toInt());
      TimeMemory3 = millis();
    }
    else {
      inputMessage = "No message sent";
    }
    if(ToggleButtonState)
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
      StrSliderValue[1] = inputMessage;
      Iot_Com.set_zone_level(ZONE_2, (Iot_Level_t)inputMessage.toInt());
      TimeMemory3 = millis();
    }
    else {
      inputMessage = "No message sent";
    }
    if(ToggleButtonState)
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
      StrSliderValue[2] = inputMessage;
      Iot_Com.set_zone_level(ZONE_3, (Iot_Level_t)inputMessage.toInt());
      TimeMemory3 = millis();
    }
    else {
      inputMessage = "No message sent";
    }
    if(ToggleButtonState)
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
      StrSliderValue[3] = inputMessage;
      Iot_Com.set_zone_level(ZONE_4, (Iot_Level_t)inputMessage.toInt());
      TimeMemory3 = millis();
    }
    else {
      inputMessage = "No message sent";
    }
    if(ToggleButtonState)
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
      //Send_SelectZone(inputMessage.toInt());     
    }
    else {
      inputMessage = "No message sent";
    }
    request->send(200, "text/plain", "OK");
  });
  //-------------------------------------
  server.on("/push", HTTP_GET, [] (AsyncWebServerRequest *request) {
    select_color = (Colors_t)(((uint8_t)select_color + 1) % NUMBER_OF_COLOR);
    request->send(200, "text/plain", "ok");
  });
  //-------------------------------------
  wifiMacString = WiFi.macAddress();   
  //------------------------------------
}
/**************************************************************************/
Iot_DeviceStatus_t device_status;
void loop() 
{
  ////////////////////////////////////////////////////////
  Iot_Com.procces();  
  ////////////////////////////////////////////////////////
  if ((millis() - TimeMemory2) > STRING_PROCCES_PERIOD) 
  {
      TimeMemory2 = millis();
      WsLed_Control.loop();
      //-----------------------------------------
      Iot_ZoneErrors_t errors; 
      Iot_ZoneStatus_t status; 
      Iot_Level_t level; 
      uint8_t timer_min;
      bool dot;
      for(uint8_t zone = 0; zone < IOT_NUMBER_OF_ZONE; zone++)
      {                   
          errors.value=Iot_Com.get_zone_error((Zone_t)zone);       
          status.value=Iot_Com.get_zone_status((Zone_t)zone);
          level=Iot_Com.get_zone_level((Zone_t)zone);
          dot=Iot_Com.get_zone_dot_status((Zone_t)zone);
          timer_min=Iot_Com.get_zone_timer_value((Zone_t)zone);
          
          if(level > LEVEL_0)
          {
            WsLed_Control.set_zone_color((Led_Zone_t)zone, select_color);
          }
          else
          {
            WsLed_Control.set_zone_color((Led_Zone_t)zone, BLANK);
          }

          if(errors.bits.F1_error)
          {
            StrZoneDisplayValue[zone] = "<span style=\"color: red;\">Error-F1</span>";
            StrSliderValue[zone] = "0"; 
          }
          else if(errors.bits.E1_error)
          {
            StrZoneDisplayValue[zone] = "<span style=\"color: red;\">Error-E1</span>";
            StrSliderValue[zone] = "0"; 
          }    
          else if(errors.bits.E2_error)
          {
            StrZoneDisplayValue[zone] = "<span style=\"color: red;\">Error-E2</span>";
            StrSliderValue[zone] = "0"; 
          }    
          else if(errors.bits.E3_error)
          {
            StrZoneDisplayValue[zone] = "<span style=\"color: red;\">Error-E3</span>";
            StrSliderValue[zone] = "0"; 
          }    
          else if(errors.bits.E4_error)
          {
            StrZoneDisplayValue[zone] = "<span style=\"color: red;\">Error-E4</span>";
            StrSliderValue[zone] = "0"; 
          }
          else if(Iot_Com.get_device_status() == DEVICE_PAUSE)
          {
            StrZoneDisplayValue[zone] = "Pause";
          }
          else if(status.bits.no_pan)   
          {
            StrZoneDisplayValue[zone] = "<b><span style=\"color: blue;\">No Pan</span></b>";
          }
          else if(status.bits.heat)   
          {
            StrZoneDisplayValue[zone] = "<b><span style=\"color: red;\">Heat</span></b>";
          }                   
          else if(status.bits.stby)   
          {
            StrZoneDisplayValue[zone] = "Ready";
          }   
          else if(status.bits.burning)               
          {
            if(level <= LEVEL_9)
            {
              StrZoneDisplayValue[zone] = "<b>Level " + String((char)('0' + level)) + "</b>";
            }           
            else
            {
              StrZoneDisplayValue[zone] = "<b>Level Boost</b>";
            }
          }
          else
          {
            if(device_status == DEVICE_ON || device_status == DEVICE_LOCK)
            {
              StrZoneDisplayValue[zone] = "<b><span style=\"color: Green;\">Ready</span></b>";
            }
            else
            {
              StrZoneDisplayValue[zone] = "OFF";
            }
          }
          if(dot)
          {
              if(timer_min > 0)
              {
                  StrZoneDisplayValue[zone] += " (T: " + String(timer_min) + " min)";
              }
              else
              {
                StrZoneDisplayValue[zone] += " (T)";
              }
          }
      }      
  }
  ////////////////////////////////////////////////////////
  if ((millis() - TimeMemory3) > 500) 
  {
      TimeMemory3 = millis();   
      device_status = Iot_Com.get_device_status();          
      switch(device_status)
      {
        case DEVICE_ON:
        case DEVICE_LOCK:
        case DEVICE_PAUSE:
          digitalWrite(LED_BUILTIN, HIGH);
          ToggleButtonState=true;
          for(uint8_t zone=0;zone<IOT_NUMBER_OF_ZONE;zone++)
          {
              char ch = (char)(Iot_Com.get_zone_level((Zone_t)zone) + '0');
              if(IS_IT_NUMBER(ch))
              {
                 StrSliderValue[zone] = String(ch);            
              }
              else
              {
                StrSliderValue[zone] = "10";
              }              
          }        
        break;
        case DEVICE_OFF:                
          digitalWrite(LED_BUILTIN, LOW);
          for(uint8_t zone=0;zone<IOT_NUMBER_OF_ZONE;zone++)
          {
            StrSliderValue[zone] = "0";  
          }        
          ToggleButtonState=false;
          break;
        default:
          wdt_pass_status=false;
        break;
      }
  }
  ////////////////////////////////////////////////////////
  if ((millis() - TimeMemory1) > LOCAL_IP_SAVE_PERIOD) {
    //Check WiFi connection status
    TimeMemory1 = millis();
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
          wdt_pass_status=true;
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
          wdt_pass_status=false;
          Serial.print("Error code: ");
          Serial.println(httpResponseCode);
        }
        http.end();
      }
      else
      {
        if(wdt_pass_status == true)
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
  }
  ////////////////////////////////////////////////////////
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