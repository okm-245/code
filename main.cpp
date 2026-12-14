#include <Arduino.h>
#include <WiFiMulti.h>
#define WIFINAME "A5602"
#define WIFIPASSWORD "02946BD8"
 
void setup()
{
  Serial2.begin(115200);
  Serial.begin(115200);
}
 
void loop()
{
 
  String message = Serial2.readString();
  if (!message.isEmpty())
  {
    Serial.println("接收到数据: " + message);
    Serial2.println("ESP32接收到数据"); // 可以选择添加换行符
  }
}