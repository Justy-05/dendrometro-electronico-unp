#include <Wire.h>
#include <Adafruit_ADS1X15.h>

Adafruit_ADS1115 ads;

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);

  if (!ads.begin(0x48)) {
    Serial.println("ERROR: ADS1115 no detectado");
    while (1) {
      delay(1000);
    }
  }

  // Rango de conversion +/-4.096 V
  ads.setGain(GAIN_ONE);
  ads.setDataRate(RATE_ADS1115_128SPS);

  Serial.println("DENDROMETRO V1");
  Serial.println("Prueba de potenciometro B103");
}

void loop() {
  int16_t raw0 = ads.readADC_SingleEnded(0);
  float vwiper = ads.computeVolts(raw0);

  int16_t raw1 = ads.readADC_SingleEnded(1);
  float vexc = ads.computeVolts(raw1);

  float porcentaje = 0;

  if (vexc > 0.1) {
    porcentaje = 100.0 * vwiper / vexc;
  }

  Serial.print("ADC: ");
  Serial.print(raw0);

  Serial.print(" | Vcursor: ");
  Serial.print(vwiper, 5);

  Serial.print(" V | Vexc: ");
  Serial.print(vexc, 5);

  Serial.print(" V | Posicion: ");
  Serial.print(porcentaje, 2);

  Serial.println(" %");

  delay(500);
}