#include <Wire.h>
#include "MAX30100_PulseOximeter.h"
#define REPORTING_PERIOD_MS     2000
PulseOximeter pox;
uint32_t tsLastReport = 0;
void onBeatDetected() {
  Serial.println("Latido detectado!");
}
void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);  // SDA, SCL para esp32
  // Inicializa el sensor 
  if (!pox.begin()) {
    Serial.println("No se pudo encontrar MAX30100. Verifica conexiones.");
    while (1);
  }
  Serial.println("MAX30100 inicializado correctamente.");
  pox.setIRLedCurrent(MAX30100_LED_CURR_7_6MA); // Corriente del LED 
  pox.setOnBeatDetectedCallback(onBeatDetected);
}
void loop() {
  pox.update();
  if (millis() - tsLastReport > REPORTING_PERIOD_MS) {
    tsLastReport = millis();
    Serial.print("BPM: ");
    Serial.print(pox.getHeartRate());
    Serial.print(" | SpO2: ");
    Serial.println(pox.getSpO2());
    Serial.print(" | temperatura: ");
    Serial.println(pox.temp());
    
  }
}