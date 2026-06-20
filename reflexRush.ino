#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

#define TOUCH_PIN D7
#define GREEN_LED D3
#define RED_LED D4
#define BUZZER D8

const char* ssid = "jiohouse2.4";
const char* password = "4561pahwa";

ESP8266WebServer server(80);

bool touchEvent = false;

unsigned long lastTouch = 0;

void handleData()
{
  server.sendHeader("Access-Control-Allow-Origin","*");
  String json = "{";
  json += "\"touch\":" + String(touchEvent);
  json += "}";

  server.send(200,"application/json",json);

  touchEvent = false;
}

void handleReady()
{
  server.sendHeader("Access-Control-Allow-Origin","*");
  digitalWrite(GREEN_LED,HIGH);
  digitalWrite(RED_LED,LOW);

  server.send(200,"text/plain","READY");
}

void handleTapNow()
{
  server.sendHeader("Access-Control-Allow-Origin","*");
  digitalWrite(GREEN_LED,LOW);
  digitalWrite(RED_LED,HIGH);

  tone(BUZZER,1000,150);

  server.send(200,"text/plain","GO");
}

void handleReset()
{
  server.sendHeader("Access-Control-Allow-Origin","*");
  digitalWrite(GREEN_LED,HIGH);
  digitalWrite(RED_LED,LOW);

  server.send(200,"text/plain","RESET");
}

void setup()
{
  Serial.begin(115200);

  pinMode(TOUCH_PIN,INPUT);

  pinMode(GREEN_LED,OUTPUT);
  pinMode(RED_LED,OUTPUT);
  pinMode(BUZZER,OUTPUT);

  digitalWrite(GREEN_LED,HIGH);
  digitalWrite(RED_LED,LOW);

  WiFi.begin(ssid,password);

  while(WiFi.status()!=WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println();
  Serial.println("Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.on("/data",handleData);
  server.on("/ready",handleReady);
  server.on("/tapnow",handleTapNow);
  server.on("/reset",handleReset);

  server.begin();
}

void loop()
{
  server.handleClient();

  if(digitalRead(TOUCH_PIN))
  {
    if(millis()-lastTouch>300)
    {
      touchEvent=true;
      Serial.println("Touched detected");
      lastTouch=millis();
    }
  }
}