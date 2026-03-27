#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <TinyGPS++.h>

RF24 radio(4, 5);
const byte address[6] = "00001";

TinyGPSPlus gps;
HardwareSerial gpsSerial(2);

float latSum = 0, lonSum = 0;
int count = 0;
unsigned long lastTime = 0;

void setup() {
  Serial.begin(9600);
  gpsSerial.begin(9600, SERIAL_8N1, 16, 17);

  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);
  radio.setDataRate(RF24_250KBPS);
  radio.setChannel(108);
  radio.setAutoAck(false);
  radio.stopListening();
}

void loop() {

  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  if (millis() - lastTime >= 1000) {
    lastTime = millis();

    if (gps.location.isValid()) {
      latSum += gps.location.lat();
      lonSum += gps.location.lng();
      count++;

      Serial.print("TX Sample: ");
      Serial.print(gps.location.lat(), 6);
      Serial.print(",");
      Serial.println(gps.location.lng(), 6);
    }

    if (count == 3) {
      float avgLat = latSum / 3.0;
      float avgLon = lonSum / 3.0;

      char data[32];
      snprintf(data, sizeof(data), "%.6f,%.6f", avgLat, avgLon);

      radio.write(data, sizeof(data));

      Serial.println("TX AVG Sent:");
      Serial.println(data);
      Serial.println("------------------");

      latSum = 0;
      lonSum = 0;
      count = 0;
    }
  }
}