#include <Arduino.h>
#include <TinyGPS++.h>

// ===============================
// GPS Configuration
// ===============================
TinyGPSPlus gps;

HardwareSerial GPS(2);

// GPS TX -> ESP32 GPIO16
// GPS RX -> ESP32 GPIO17
#define GPS_RX 16
#define GPS_TX 17

void setup() {
  Serial.begin(115200);

  // NEO-6M default baud rate
  GPS.begin(9600, SERIAL_8N1, GPS_RX, GPS_TX);

  Serial.println();
  Serial.println("================================");
  Serial.println("      ESP32 NEO-6M GPS TEST");
  Serial.println("================================");
  Serial.println("Waiting for GPS data...");
  Serial.println();
}

void loop() {

  // Read GPS data
  while (GPS.available()) {
    char c = GPS.read();

    // Feed character to TinyGPS++
    gps.encode(c);
  }

  // Display location when updated
  if (gps.location.isUpdated()) {

    Serial.println("-------------------------------");

    Serial.print("GPS FIX: ");

    if (gps.location.isValid()) {
      Serial.println("YES");
    } else {
      Serial.println("NO");
    }

    Serial.print("Latitude:  ");
    Serial.println(gps.location.lat(), 6);

    Serial.print("Longitude: ");
    Serial.println(gps.location.lng(), 6);

    Serial.print("Satellites: ");
    
    if (gps.satellites.isValid()) {
      Serial.println(gps.satellites.value());
    } else {
      Serial.println("N/A");
    }

    Serial.print("Altitude:   ");

    if (gps.altitude.isValid()) {
      Serial.print(gps.altitude.meters());
      Serial.println(" m");
    } else {
      Serial.println("N/A");
    }

    Serial.print("HDOP:       ");

    if (gps.hdop.isValid()) {
      Serial.println(gps.hdop.hdop());
    } else {
      Serial.println("N/A");
    }

    Serial.println("-------------------------------");
  }

  // If no GPS characters are received
  static unsigned long lastCheck = 0;

  if (millis() - lastCheck > 3000) {
    lastCheck = millis();

    Serial.print("GPS characters processed: ");
    Serial.println(gps.charsProcessed());

    if (gps.charsProcessed() < 10) {
      Serial.println("WARNING: No GPS data received!");
      Serial.println("Check TX/RX/GND connections.");
    }
  }
}