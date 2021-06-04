/*
    GTM Hob Control

    Created on: May 30, 2021

    Author: Coskun ERGAN

    V-1.0

    // AP IP = 192.168.4.1
*/

// loader.php POST 
// http://www.coskunergan.com/loader.php?ip=10.15.16.666&no=1234
#include <ESPAsyncWebServer.h>
#include <ESPAsyncTCP.h>
#include <EEPROM.h>
#include "SyncClient.h"

//Variables
int i = 0;
int statusCode;
int LedState = 0;
const char *ssid = "text";
const char *passphrase = "text";
String st;
String content;

//Function Decalration
bool testWifi(void);
void launchWeb(void);
void setupAP(void);

//--------- GTM webpage----------------
String serverPath = "coskunergan.com/loader.php";

const char *PARAM_INPUT_1 = "state";
const char *PARAM_INPUT_2 = "value";

const int output = 2;

String timerSliderValue1 = "0";
String timerSliderValue2 = "0";
String timerSliderValue3 = "0";
String timerSliderValue4 = "0";

// Create AsyncWebServer object on port 80
AsyncWebServer server(80);

//const char post_html_start[] PROGMEM = R"rawliteral(
//<!DOCTYPE html>
//<html>
//   <head>
//      <meta http-equiv = "refresh" content = "3; url = http://www.coskunergan.com/loader.php)rawliteral";
//
//String post_html_arg = "?ip=10.15.16.99&no=1234\"/>";
//
//const char post_html_end[] PROGMEM = R"rawliteral(
//</head>
//</html>
//)rawliteral";

//String post_html = "";

const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>GTM Hob Control</title>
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
  <h2>GTM Hob Control</h2>
  <p>Zone 1 Level <span id="timerValue1">%TIMERVALUE1%</span> </p>
  <p><input type="range" oninput="updateSliderTimer1(this)" id="timerSlider1" min="0" max="10" value="%TIMERVALUE1%" step="1" class="slider2"></p>  
  <p>Zone 2 Level <span id="timerValue2">%TIMERVALUE2%</span> </p>
  <p><input type="range" oninput="updateSliderTimer2(this)" id="timerSlider2" min="0" max="10" value="%TIMERVALUE2%" step="1" class="slider2"></p>  
  <p>Zone 3 Level <span id="timerValue3">%TIMERVALUE3%</span> </p>
  <p><input type="range" oninput="updateSliderTimer3(this)" id="timerSlider3" min="0" max="10" value="%TIMERVALUE3%" step="1" class="slider2"></p>  
  <p>Zone 4 Level <span id="timerValue4">%TIMERVALUE4%</span> </p>
  <p><input type="range" oninput="updateSliderTimer4(this)" id="timerSlider4" min="0" max="10" value="%TIMERVALUE4%" step="1" class="slider2"></p>  
  <p>Power On/Off</p>
  %BUTTONPLACEHOLDER%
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
     document.getElementById("timerValue1").innerHTML = "0";
     document.getElementById("timerSlider1").value ="0";
     document.getElementById("timerValue2").innerHTML = "0";
     document.getElementById("timerSlider2").value ="0";
     document.getElementById("timerValue3").innerHTML = "0";
     document.getElementById("timerSlider3").value ="0";
     document.getElementById("timerValue4").innerHTML = "0";
     document.getElementById("timerSlider4").value ="0";
  }
}
function updateSliderTimer1(element) {
  var sliderValue = document.getElementById("timerSlider1").value;
  if(document.getElementById("output").checked == false)
  {
     document.getElementById("timerValue1").innerHTML = "0";
     document.getElementById("timerSlider1").value ="0";
  }
  else
  {
    if(sliderValue == "10")
    {
      document.getElementById("timerValue1").innerHTML = "Boost";  
    }
    else
    {
      document.getElementById("timerValue1").innerHTML = sliderValue;
    }
  }
  var xhr = new XMLHttpRequest();
  xhr.open("GET", "/slider1?value="+sliderValue, true);
  xhr.send();
}
function updateSliderTimer2(element) {
  var sliderValue = document.getElementById("timerSlider2").value;
  if(document.getElementById("output").checked == false)
  {
     document.getElementById("timerValue2").innerHTML = "0";
     document.getElementById("timerSlider2").value ="0";
  }
  else
  {
    if(sliderValue == "10")
    {
      document.getElementById("timerValue2").innerHTML = "Boost";  
    }
    else
    {
      document.getElementById("timerValue2").innerHTML = sliderValue;
    }
  }
  var xhr = new XMLHttpRequest();
  xhr.open("GET", "/slider2?value="+sliderValue, true);
  xhr.send();
}
function updateSliderTimer3(element) {
  var sliderValue = document.getElementById("timerSlider3").value;
  if(document.getElementById("output").checked == false)
  {
     document.getElementById("timerValue3").innerHTML = "0";
     document.getElementById("timerSlider3").value ="0";
  }
  else
  {
    if(sliderValue == "10")
    {
      document.getElementById("timerValue3").innerHTML = "Boost";  
    }
    else
    {
      document.getElementById("timerValue3").innerHTML = sliderValue;
    }
  }
  var xhr = new XMLHttpRequest();
  xhr.open("GET", "/slider3?value="+sliderValue, true);
  xhr.send();
}
function updateSliderTimer4(element) {
  var sliderValue = document.getElementById("timerSlider4").value;
  if(document.getElementById("output").checked == false)
  {
     document.getElementById("timerValue4").innerHTML = "0";
     document.getElementById("timerSlider4").value ="0";
  }
  else
  {
    if(sliderValue == "10")
    {
      document.getElementById("timerValue4").innerHTML = "Boost";  
    }
    else
    {
      document.getElementById("timerValue4").innerHTML = sliderValue;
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

// Replaces placeholder with button section in your web page
String processor(const String& var){
  //Serial.println(var);
  if(var == "BUTTONPLACEHOLDER"){
    String buttons = "";
    String outputStateValue = outputState();
    buttons+= "<p><label class=\"switch\"><input type=\"checkbox\" onchange=\"toggleCheckbox(this)\" id=\"output\" " + outputStateValue + "><span class=\"slider\"></span></label></p>";
    return buttons;
  }
  else if(var == "TIMERVALUE1"){
    return timerSliderValue1;  
  }
  else if(var == "TIMERVALUE2"){
    return timerSliderValue2;
  }  
  else if(var == "TIMERVALUE3"){
    return timerSliderValue3;
  }
  else if(var == "TIMERVALUE4"){
    return timerSliderValue4;
  }
  return String();
}

String outputState(){
  if(LedState){
    return "checked";
  }
  else {
    return "";
  }
  return "";
}
//-------------------------------------

 
void setup()
{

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
    Serial.print(".");
    delay(100);
  }

   Serial.println(WiFi.localIP());


    //delay(500);

//    postRequest("loader.php?ip=11.22.33.44&no=1234","www.coskunergan.com")
  // Route for root / web page
//   server.on("/post",HTTP_POST, [](AsyncWebServerRequest * request) {
//      IPAddress ip = WiFi.softAPIP();
//      String ipStr = String(ip[0]) + '.' + String(ip[1]) + '.' + String(ip[2]) + '.' + String(ip[3]);
//      content ="http:\\\\www.coskunergan.com\\loader.php?ip=";
//      content += ipStr;      
//      content += "&no=";
//      content += "1234";           
//     // Serial.println(content);
//      request->send(200, "text/plain", content);
//    });
   delay(500);

  SyncClient client;
  if(!client.connect("www.coskunergan.com", 80)){
    Serial.println("Connect Failed");
    //return;
  }
  client.setTimeout(2);
  if(client.printf("GET / HTTP/1.1\r\nHost: www.coskunergan.com\r\nConnection: close\r\n\r\n") > 0){
    while(client.connected() && client.available() == 0){
      delay(1);
    }
    while(client.available()){
      Serial.write(client.read());
    }
    if(client.connected()){
      client.stop();
    }
  } else {
    client.stop();
    Serial.println("Send Failed");
    while(client.connected()) delay(0);
  }    

//  SyncClient client;
//  //if(!client.connect("coskunergan.com/loader.php?ip=11.22.33.44&no=1234", 80)){  
//  if(!client.connect("www.coskunergan.com", 80)){        
//    Serial.println("Connect Failed");    
//  }
//  else
//  {
//    String host ="www.coskunergan.com";
//    String url = "loader.php";    
//    url += "?ip=";
//    url += "11.22.33.44";
//    url += "&no=";
//    url += "1234";
//    client.print(String("POST ") + url + " HTTP/1.1\r\n" +
//    "Host: " + host + "\r\n" +
//    "Connection: close\r\n\r\n");
//
//
//    client.print(String("POST ") + url + " HTTP/1.1\r\n" +
//                 "Host: " + host + "\r\n" +
//                 //"Connection: close\r\n" +
//                 "Content-Type: application/json\r\n" +
//                 "Content-Length: " + data.length() + "\r\n" +
//                 "\r\n" + // This is the extra CR+LF pair to signify the start of a body
//                 data + "\n");
//
//    
//    delay(10);    
//    Serial.println(url);      
    //if(client.printf("POST /api/?data={\"Hello\":\"World\"}&sleep=3 HTTP/1.1\r\nHost: coskunergan.com/loader.php?ip=11.22.33.44&no=1234\r\n\r\n") == 0)    
    {
      //Serial.println("Connect 2 Failed");      
    }
 // }

//  delay(5000);
//    
//  // Route for root / web page
//  server.on("/", HTTP_GET, [](AsyncWebServerRequest * request) {
//    request->send_P(200, "text/html", index_html, processor);
//  });
//
//  // Send a GET request to <ESP_IP>/update?state=<inputMessage>
//  server.on("/update", HTTP_GET, [] (AsyncWebServerRequest * request) {
//    String inputMessage;
//    // GET input1 value on <ESP_IP>/update?state=<inputMessage>
//    if (request->hasParam(PARAM_INPUT_1)) {
//      inputMessage = request->getParam(PARAM_INPUT_1)->value();
//      //digitalWrite(output,inputMessage.toInt());
//      LedState=inputMessage.toInt();
//    }
//    else {
//      inputMessage = "No message sent";
//    }
//    Serial.print("PW:");
//    Serial.println(inputMessage);
//    request->send(200, "text/plain", "OK");
//  });
//
//  // Send a GET request to <ESP_IP>/slider?value=<inputMessage>
//  server.on("/slider1", HTTP_GET, [] (AsyncWebServerRequest * request) {
//    String inputMessage;
//    // GET input1 value on <ESP_IP>/slider?value=<inputMessage>
//    if (request->hasParam(PARAM_INPUT_2)) {
//      inputMessage = request->getParam(PARAM_INPUT_2)->value();
//      timerSliderValue1 = inputMessage;
//    }
//    else {
//      inputMessage = "No message sent";
//    }
//    if(LedState)
//    {
//      Serial.print("Z1:");
//      Serial.println(inputMessage);
//    }
//    request->send(200, "text/plain", "OK");
//  });
//  server.on("/slider2", HTTP_GET, [] (AsyncWebServerRequest * request) {
//    String inputMessage;
//    // GET input1 value on <ESP_IP>/slider?value=<inputMessage>
//    if (request->hasParam(PARAM_INPUT_2)) {
//      inputMessage = request->getParam(PARAM_INPUT_2)->value();
//      timerSliderValue2 = inputMessage;
//    }
//    else {
//      inputMessage = "No message sent";
//    }
//    if(LedState)
//    {
//      Serial.print("Z2:");
//      Serial.println(inputMessage);
//    }
//    request->send(200, "text/plain", "OK");
//  });  
//  server.on("/slider3", HTTP_GET, [] (AsyncWebServerRequest * request) {
//    String inputMessage;
//    // GET input1 value on <ESP_IP>/slider?value=<inputMessage>
//    if (request->hasParam(PARAM_INPUT_2)) {
//      inputMessage = request->getParam(PARAM_INPUT_2)->value();
//      timerSliderValue3 = inputMessage;
//    }
//    else {
//      inputMessage = "No message sent";
//    }
//    if(LedState)
//    {
//      Serial.print("Z3:");
//      Serial.println(inputMessage);
//    }
//    request->send(200, "text/plain", "OK");
//  });
//      server.on("/slider4", HTTP_GET, [] (AsyncWebServerRequest * request) {
//    String inputMessage;
//    // GET input1 value on <ESP_IP>/slider?value=<inputMessage>
//    if (request->hasParam(PARAM_INPUT_2)) {
//      inputMessage = request->getParam(PARAM_INPUT_2)->value();
//      timerSliderValue4 = inputMessage;
//    }
//    else {
//      inputMessage = "No message sent";
//    }
//    if(LedState)
//    {
//      Serial.print("Z4:");
//      Serial.println(inputMessage);
//    }
//    request->send(200, "text/plain", "OK");
//  });
  //server.begin();
  //-------------------------------------
  
}
void loop() {
  if ((WiFi.status() == WL_CONNECTED))
  {
    if (LedState)
    {
      digitalWrite(LED_BUILTIN, LOW);
    }
    else
    {
      digitalWrite(LED_BUILTIN, HIGH);
      timerSliderValue1 = "0";
      timerSliderValue2 = "0";
      timerSliderValue3 = "0";
      timerSliderValue4 = "0";      
    }
    delay(500);
    //LedState=!LedState;
  }
  else
  {
  }
}

//-------- Fuctions used for WiFi credentials saving and connecting to it which you do not need to change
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
  }
  Serial.println("");
  Serial.println("Connect timed out, opening AP");
  return false;
}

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
      Serial.println((WiFi.encryptionType(i) == ENC_TYPE_NONE) ? " " : "*");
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
    st += (WiFi.encryptionType(i) == ENC_TYPE_NONE) ? " " : "*";
    st += "</li>";
  }
  st += "</ol>";
  delay(100);
  WiFi.softAP("GTM_Smart_Hob", "");
  Serial.println("softap");
  launchWeb();
  Serial.println("over");
}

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
        ESP.reset();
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
