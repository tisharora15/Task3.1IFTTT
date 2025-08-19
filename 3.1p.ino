#include <SPI.h>
#include <WiFiNINA.h>
#include <Wire.h>
#include <BH1750.h>

char ssid[] = "Helping poor is a good virtue";        
char pass[] = "123456789";    
int status = WL_IDLE_STATUS;

String iftttKey   = "isMpZqQRMPnOnHs82DimGxzL1_wRzbQT6JXpq3pS8g2";   
String eventStart = "start";          
String eventStop  = "stop";            

const char server[] = "maker.ifttt.com";
WiFiSSLClient client;

BH1750 lightMeter;
int threshold = 20;    
bool sunlightState = false;  

void setup() {
  Serial.begin(9600);


    status = WiFi.begin(ssid, pass);
  
  

  Wire.begin();
  lightMeter.begin(BH1750::CONTINUOUS_HIGH_RES_MODE)
    
  
}


float readLight() {
  float lux = lightMeter.readLightLevel();
  Serial.print("Light: ");
  Serial.print(lux);
  Serial.println(" lux");
  return lux;
}

void loop() {
  float lux = readLight();  
  if (lux > threshold && !sunlightState) {
    sendIFTTT(eventStart);
    sunlightState = true;
  }

  if (lux <= threshold && sunlightState) {
    sendIFTTT(eventStop);
    sunlightState = false;
  }

  delay(3000);  
}

void sendIFTTT(String eventName) {
  if (client.connect(server, 443)) {
    String url = "/trigger/" + eventName + "/with/key/" + iftttKey;
    client.print("GET " + url + " HTTP/1.1\r\n");
    client.print("Host: " + String(server) + "\r\n");
    client.print("Connection: close\r\n\r\n");
    Serial.println("Sent event: " + eventName);
  } 
}
