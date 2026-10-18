
#include <Arduino.h>

HardwareSerial sim900(2);

#define SIM_RX 16
#define SIM_TX 17

const char PHONE[] = "+xxxxxxxxxxxx"; // Replace with your phone number

void setup() {
  Serial.begin(115200);

  sim900.begin(9600, SERIAL_8N1, SIM_RX, SIM_TX);

  delay(3000);

  Serial.println("SIM900A Starting...");

  sim900.println("AT+CMGF=1");
  delay(1000);

  sim900.print("AT+CMGS=\"");
  sim900.print(PHONE);
  sim900.println("\"");

  delay(1000);

  sim900.print("Hello! ESP32 SIM900A is working.");

  sim900.write(26);

  delay(5000);

  Serial.println("SMS command sent.");
}

void loop() {
  while (sim900.available()) {
    Serial.write(sim900.read());
  }
}