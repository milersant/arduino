#include <Wire.h>
#include <Adafruit_MLX90614.h>
#include <MAX30100_PulseOximeter.h>

#define SDA_PIN 21  // D21
#define SCL_PIN 22  // D22
#define REPORT_INTERVAL 1000  // milisegundos

Adafruit_MLX90614 mlx = Adafruit_MLX90614();
PulseOximeter pox;

uint32_t tsLastReport = 0;

void onBeatDetected() {
  Serial.println("Latido detectado!");
}

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);  // Iniciar I2C en D21 y D22

  Serial.println("Inicializando sensores...");

  // Iniciar MLX90614
  if (!mlx.begin()) {
    Serial.println("Error al iniciar MLX90614. Revisa conexiones.");
    while (1);
  } else {
    Serial.println("MLX90614 listo.");
  }

  // Iniciar MAX30100
  if (!pox.begin()) {
    Serial.println("Error al iniciar MAX30100. Revisa conexiones.");
    while (1);
  } else {
    pox.setOnBeatDetectedCallback(onBeatDetected);
    Serial.println("MAX30100 listo.");
  }
}

void loop() {
  pox.update();

  if (millis() - tsLastReport > REPORT_INTERVAL) {
    Serial.print("Temp. Ambiente: ");
    Serial.print(mlx.readAmbientTempC());
    Serial.print(" °C\t");

    Serial.print("Temp. Objeto: ");
    Serial.print(mlx.readObjectTempC());
    Serial.print(" °C\t");

    Serial.print("Pulso: ");
    Serial.print(pox.getHeartRate());
    Serial.print(" bpm\tSpO2: ");
    Serial.print(pox.getSpO2());
    Serial.println(" %");

    tsLastReport = millis();
  }
}
