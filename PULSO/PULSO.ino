#include <Wire.h>
#include "MAX30105.h"
#include "heartRate.h"

MAX30105 particleSensor;
TwoWire I2Ccustom(0);  // Bus I2C para ESP32

float beatsPerMinute;
int beatAvg;
unsigned long lastBeat = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial);

  I2Ccustom.begin(21, 22); // SDA, SCL para LilyGO T-Display

if (!particleSensor.begin(I2Ccustom, I2C_SPEED_STANDARD, 0x57)) {

    Serial.println("MAX30102 no detectado. Verifica conexiones.");
    while (1);
  }

  Serial.println("MAX30102 detectado correctamente.");

  particleSensor.setup();  
  particleSensor.setPulseAmplitudeRed(0x1F);   
  particleSensor.setPulseAmplitudeIR(0x1F);    
}

void loop() {
  long irValue = particleSensor.getIR();

  if (checkForBeat(irValue)) {
    unsigned long now = millis();
    float delta = (now - lastBeat) / 1000.0;
    lastBeat = now;

    beatsPerMinute = 60 / delta;
    beatAvg = (beatAvg * 3 + beatsPerMinute) / 4;

    Serial.print("Latido detectado! BPM: ");
    Serial.println(beatAvg + 30);  // ⚠️ ¿Por qué sumas 30? (Puede distorsionar)
  }

  delay(1500); 
}
