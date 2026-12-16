#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_ADS1X15.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <RTClib.h>
#include <SD.h>
#include <LoRa.h>
#include <ModbusRTU.h>

// ============================================================
// DENDROMETRO FINAL - TRANSMISOR
// Medicion cada 1 s
// Promedio oficial: 60 muestras = 1 minuto
// SD: 1 registro/min
// LoRa: 1 paquete/min con promedio
// Modbus/OLED: valor actual
// ============================================================

// -------------------- PINES --------------------
#define I2C_SDA       21
#define I2C_SCL       22

#define SPI_SCK       18
#define SPI_MISO      19
#define SPI_MOSI      23

#define SD_CS         13

#define LORA_SS       27
#define LORA_RST      26
#define LORA_DIO0     25

#define RS485_RX      16
#define RS485_TX      17

#define BAT_PIN       34

// -------------------- DIRECCIONES --------------------
#define TMP117_ADDR      0x48
#define TMP117_TEMP_REG  0x00
#define ADS_ADDR         0x49
#define OLED_ADDR        0x3C

// -------------------- OBJETOS --------------------
Adafruit_ADS1115 ads;
Adafruit_SSD1306 display(128, 64, &Wire, -1);
RTC_DS3231 rtc;
HardwareSerial RS485Serial(2);
ModbusRTU mb;

// -------------------- CONFIG --------------------
const uint32_t SERIAL_BAUD = 115200;
const uint32_t I2C_FREQ = 50000;

const uint8_t MODBUS_ID = 1;
const uint32_t MODBUS_BAUD = 9600;

const uint32_t SAMPLE_PERIOD_MS = 1000;
const uint16_t BLOCK_SAMPLES = 60;
const int N_ADC = 8;

// -------------------- CALIBRACION --------------------
const float CAL_A = 32.554035f;
const float CAL_B = -12.267597f;

// Deriva termica experimental
const float T_CAL_REF_C = 28.108f;
const float KT_MEASURED_MM_C = 0.000119f; // 0.119 um/°C
const bool APPLY_THERMAL_COMP = false;    // recomendado: OFF por R2 bajo

// -------------------- LORA --------------------
const long LORA_FREQ = 433E6;
const uint8_t LORA_SYNC_WORD = 0x12;

// -------------------- BATERIA --------------------
// 1 solo si ya instalaste divisor 100k/100k hacia GPIO34.
#define ENABLE_BATTERY 1
const float BAT_DIVIDER_RATIO = 2.0f;
const float BAT_CAL_FACTOR = 1.000f;

// -------------------- ESTADOS --------------------
bool tmpOK = false;
bool adsOK = false;
bool rtcOK = false;
bool sdOK = false;
bool oledOK = false;
bool loraOK = false;
bool batteryOK = false;

uint16_t sdErrors = 0;

// -------------------- MEDICION ACTUAL --------------------
float tempC = NAN;
float vExc = NAN;
float vDirect = NAN;
float vMCP = NAN;
float vFil = NAN;
float ratio = NAN;

float diameterRaw_mm = NAN;
float diameterComp_mm = NAN;
float radius_mm = NAN;

bool zeroActive = false;
float zeroDiameter_mm = NAN;
float deltaD_um = 0.0f;

float battery_V = NAN;
float battery_pct = NAN;

// -------------------- PROMEDIO DE 1 MINUTO --------------------
double sumD = 0.0;
double sumD2 = 0.0;
double sumT = 0.0;
double sumRatio = 0.0;
uint16_t blockCount = 0;
uint16_t tempBlockCount = 0;

float avgD_mm = NAN;
float avgT_C = NAN;
float avgRatio = NAN;
float avgSD_um = NAN;
float avgDelta_um = 0.0f;

uint32_t totalSamples = 0;
uint32_t blockNumber = 0;

// -------------------- RTC --------------------
uint16_t rtcYear = 0;
uint16_t rtcMMDD = 0;
uint16_t rtcHHMM = 0;
char rtcText[24] = "NO_RTC";

uint32_t tSample = 0;

// ============================================================
// TMP117
// ============================================================
bool readTMP117(float &t)
{
  Wire.beginTransmission(TMP117_ADDR);
  Wire.write(TMP117_TEMP_REG);

  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom((uint8_t)TMP117_ADDR, (uint8_t)2) != 2) return false;

  uint8_t msb = Wire.read();
  uint8_t lsb = Wire.read();
  int16_t raw = (int16_t)(((uint16_t)msb << 8) | lsb);

  t = raw * 0.0078125f;
  return true;
}

// ============================================================
// ADS1115
// ============================================================
float readADS(uint8_t ch)
{
  ads.readADC_SingleEnded(ch); // descartar primera conversion

  int32_t sum = 0;
  for (int i = 0; i < N_ADC; i++) {
    sum += ads.readADC_SingleEnded(ch);
  }

  float raw = (float)sum / (float)N_ADC;
  return raw * 0.000125f; // GAIN_ONE
}

// ============================================================
// BATERIA
// ============================================================
void readBattery()
{
#if ENABLE_BATTERY
  uint32_t mv = analogReadMilliVolts(BAT_PIN);
  battery_V = (mv / 1000.0f) * BAT_DIVIDER_RATIO * BAT_CAL_FACTOR;

  batteryOK = (battery_V >= 3.0f && battery_V <= 4.35f);

  if (battery_V <= 3.20f) battery_pct = 0.0f;
  else if (battery_V >= 4.20f) battery_pct = 100.0f;
  else battery_pct = (battery_V - 3.20f) * 100.0f;
#else
  battery_V = NAN;
  battery_pct = NAN;
  batteryOK = false;
#endif
}

// ============================================================
// RTC
// ============================================================
void updateRTC()
{
  if (!rtcOK) {
    rtcYear = rtcMMDD = rtcHHMM = 0;
    strcpy(rtcText, "NO_RTC");
    return;
  }

  DateTime now = rtc.now();

  rtcYear = now.year();
  rtcMMDD = now.month() * 100 + now.day();
  rtcHHMM = now.hour() * 100 + now.minute();

  snprintf(
    rtcText, sizeof(rtcText),
    "%04d-%02d-%02d %02d:%02d:%02d",
    now.year(), now.month(), now.day(),
    now.hour(), now.minute(), now.second()
  );
}

// ============================================================
// STATUS MODBUS
// bit0 TMP | bit1 ADS | bit2 RTC | bit3 SD | bit4 OLED
// bit5 LoRa | bit6 calibracion | bit7 ZERO | bit8 bateria
// ============================================================
uint16_t getStatus()
{
  uint16_t s = 0;

  if (tmpOK)      s |= (1 << 0);
  if (adsOK)      s |= (1 << 1);
  if (rtcOK)      s |= (1 << 2);
  if (sdOK)       s |= (1 << 3);
  if (oledOK)     s |= (1 << 4);
  if (loraOK)     s |= (1 << 5);

  s |= (1 << 6);

  if (zeroActive) s |= (1 << 7);
  if (batteryOK)  s |= (1 << 8);

  return s;
}

// ============================================================
// MEDICION
// ============================================================
bool measureAll()
{
  tmpOK = readTMP117(tempC);

  vFil    = readADS(0);
  vExc    = readADS(1);
  vDirect = readADS(2);
  vMCP    = readADS(3);

  if (vExc < 3.20f || vExc > 3.38f) return false;

  ratio = vDirect / vExc;
  if (ratio < -0.02f || ratio > 1.05f) return false;

  diameterRaw_mm = CAL_A + CAL_B * ratio;

  if (APPLY_THERMAL_COMP && tmpOK) {
    diameterComp_mm =
      diameterRaw_mm - KT_MEASURED_MM_C * (tempC - T_CAL_REF_C);
  } else {
    diameterComp_mm = diameterRaw_mm;
  }

  radius_mm = diameterComp_mm / 2.0f;

  if (zeroActive) {
    deltaD_um = (diameterComp_mm - zeroDiameter_mm) * 1000.0f;
  } else {
    deltaD_um = 0.0f;
  }

  readBattery();
  updateRTC();

  totalSamples++;
  return true;
}

// ============================================================
// ACUMULAR 60 MUESTRAS
// ============================================================
void accumulateSample()
{
  sumD += diameterComp_mm;
  sumD2 += (double)diameterComp_mm * diameterComp_mm;
  sumRatio += ratio;

  if (tmpOK) {
    sumT += tempC;
    tempBlockCount++;
  }

  blockCount++;
}

// ============================================================
// FINALIZAR PROMEDIO
// ============================================================
bool finalizeAverage()
{
  if (blockCount < BLOCK_SAMPLES) return false;

  avgD_mm = sumD / blockCount;
  avgRatio = sumRatio / blockCount;
  avgT_C = tempBlockCount > 0 ? (sumT / tempBlockCount) : NAN;

  double varD = 0.0;
  if (blockCount > 1) {
    varD =
      (sumD2 - (sumD * sumD / blockCount)) /
      (blockCount - 1);
  }
  if (varD < 0) varD = 0;

  avgSD_um = sqrt(varD) * 1000.0f;

  if (zeroActive) {
    avgDelta_um = (avgD_mm - zeroDiameter_mm) * 1000.0f;
  } else {
    avgDelta_um = 0.0f;
  }

  blockNumber++;

  sumD = 0.0;
  sumD2 = 0.0;
  sumT = 0.0;
  sumRatio = 0.0;
  blockCount = 0;
  tempBlockCount = 0;

  return true;
}

// ============================================================
// MODBUS
// ============================================================
void writeU32(uint16_t reg, uint32_t value)
{
  mb.Hreg(reg,     (uint16_t)(value >> 16));
  mb.Hreg(reg + 1, (uint16_t)(value & 0xFFFF));
}

void writeI32(uint16_t reg, int32_t value)
{
  writeU32(reg, (uint32_t)value);
}

void updateModbus()
{
  mb.Hreg(0, getStatus());

  int16_t t100 = tmpOK ? (int16_t)lroundf(tempC * 100.0f) : 0;
  mb.Hreg(1, (uint16_t)t100);

  mb.Hreg(2, (uint16_t)lroundf(vExc * 1000.0f));
  mb.Hreg(3, (uint16_t)lroundf(vFil * 1000.0f));

  writeU32(4, (uint32_t)lroundf(ratio * 1000000.0f));

  // contador de muestras validas modulo 65536
  mb.Hreg(6, (uint16_t)(totalSamples & 0xFFFF));

  mb.Hreg(7, rtcYear);
  mb.Hreg(8, rtcMMDD);
  mb.Hreg(9, rtcHHMM);

  writeI32(10, (int32_t)lroundf(diameterComp_mm * 1000.0f));
  writeI32(12, zeroActive ? (int32_t)lroundf(deltaD_um) : 0);

  mb.Hreg(14, sdErrors);
  mb.Hreg(15, 110); // mapa 1.10

#if ENABLE_BATTERY
  mb.Hreg(16, batteryOK ? (uint16_t)lroundf(battery_V * 1000.0f) : 0);
  mb.Hreg(17, batteryOK ? (uint16_t)lroundf(battery_pct * 10.0f) : 0);
#else
  mb.Hreg(16, 0);
  mb.Hreg(17, 0);
#endif
}

// ============================================================
// OLED
// ============================================================
void updateOLED()
{
  if (!oledOK) return;

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);

  display.print("D:");
  display.print(diameterComp_mm, 3);
  display.println(" mm");

  display.print("Avg:");
  if (!isnan(avgD_mm)) display.print(avgD_mm, 3);
  else display.print("---");
  display.println(" mm");

  display.print("dD:");
  if (zeroActive) {
    if (deltaD_um >= 0) display.print("+");
    display.print(deltaD_um, 1);
    display.println(" um");
  } else {
    display.println("SIN CERO");
  }

  display.print("T:");
  if (tmpOK) display.print(tempC, 2);
  else display.print("--");
  display.println(" C");

#if ENABLE_BATTERY
  display.print("Bat:");
  if (batteryOK) {
    display.print(battery_V, 2);
    display.print("V ");
    display.print(battery_pct, 0);
    display.println("%");
  } else {
    display.println("--");
  }
#else
  display.println("Bat:OFF");
#endif

  display.print("SD:");
  display.print(sdOK ? "OK " : "-- ");
  display.print("L:");
  display.print(loraOK ? "OK " : "-- ");
  display.print("MB:OK");

  display.display();
}

// ============================================================
// SD - 1 REGISTRO OFICIAL POR MINUTO
// ============================================================
void writeSDRecord()
{
  if (!sdOK) return;

  digitalWrite(LORA_SS, HIGH);

  File f = SD.open("/dendro.csv", FILE_APPEND);

  if (!f) {
    sdErrors++;
    sdOK = false;
    return;
  }

  f.print(rtcText);
  f.print(",");
  f.print(blockNumber);
  f.print(",");
  f.print(avgT_C, 4);
  f.print(",");
  f.print(avgRatio, 8);
  f.print(",");
  f.print(avgD_mm, 6);
  f.print(",");
  f.print(avgDelta_um, 3);
  f.print(",");
  f.print(avgSD_um, 3);
  f.print(",");
#if ENABLE_BATTERY
  if (batteryOK) {
    f.print(battery_V, 3);
    f.print(",");
    f.print(battery_pct, 1);
  } else {
    f.print("0,0");
  }
#else
  f.print("0,0");
#endif
  f.print(",");
  f.println(getStatus());

  f.close();
}

// ============================================================
// LORA - MISMO PAQUETE CADA MINUTO
// ============================================================
void sendLoRaAverage()
{
  if (!loraOK) return;

  digitalWrite(SD_CS, HIGH);

  LoRa.beginPacket();

  LoRa.print("AVG,D=");
  LoRa.print(avgD_mm, 3);

  LoRa.print(",R=");
  LoRa.print(avgD_mm / 2.0f, 3);

  LoRa.print(",dD=");
  LoRa.print(zeroActive ? avgDelta_um : 0.0f, 1);

  LoRa.print(",T=");
  if (!isnan(avgT_C)) LoRa.print(avgT_C, 2);
  else LoRa.print("NA");

  LoRa.print(",SD=");
  LoRa.print(avgSD_um, 1);

  LoRa.print(",ratio=");
  LoRa.print(avgRatio, 6);

#if ENABLE_BATTERY
  LoRa.print(",Bat=");
  if (batteryOK) LoRa.print(battery_V, 2);
  else LoRa.print("NA");
#endif

  LoRa.print(",n=");
  LoRa.print(blockNumber);

  LoRa.print(",st=");
  LoRa.print(getStatus());

  LoRa.endPacket();
}

// ============================================================
// SERIAL
// ============================================================
void printSerial()
{
  Serial.print("D=");
  Serial.print(diameterComp_mm, 3);
  Serial.print(" mm");

  Serial.print(" | dD=");
  if (zeroActive) {
    if (deltaD_um >= 0) Serial.print("+");
    Serial.print(deltaD_um, 1);
    Serial.print(" um");
  } else {
    Serial.print("SIN_CERO");
  }

  Serial.print(" | T=");
  if (tmpOK) Serial.print(tempC, 2);
  else Serial.print("ERR");

  Serial.print(" | Ratio=");
  Serial.print(ratio, 6);

  Serial.print(" | Vexc=");
  Serial.print(vExc, 4);

  Serial.print(" | MCPdiag=");
  Serial.print(fabs(vMCP - vDirect) < 0.05f ? "OK" : "REVISAR");

  Serial.print(" | CompT=");
  Serial.print(APPLY_THERMAL_COMP ? "ON" : "OFF");

#if ENABLE_BATTERY
  Serial.print(" | Bat=");
  if (batteryOK) {
    Serial.print(battery_V, 2);
    Serial.print("V");
  } else {
    Serial.print("ERR");
  }
#endif

  Serial.print(" | Status=0x");
  Serial.println(getStatus(), HEX);
}

void printAverage()
{
  Serial.println();
  Serial.print("PROM_1MIN | D=");
  Serial.print(avgD_mm, 3);
  Serial.print(" mm | dD=");
  Serial.print(avgDelta_um, 1);
  Serial.print(" um | T=");
  Serial.print(avgT_C, 2);
  Serial.print(" C | SD=");
  Serial.print(avgSD_um, 2);
  Serial.print(" um | n=");
  Serial.println(blockNumber);
}

// ============================================================
// COMANDOS SERIAL
// ============================================================
void handleSerialCommands()
{
  if (!Serial.available()) return;

  String cmd = Serial.readStringUntil('\n');
  cmd.trim();
  cmd.toUpperCase();

  if (cmd == "Z") {
    if (!isnan(diameterComp_mm)) {
      zeroDiameter_mm = diameterComp_mm;
      zeroActive = true;
      Serial.print("ZERO fijado en ");
      Serial.print(zeroDiameter_mm, 4);
      Serial.println(" mm");
    }
  }
  else if (cmd == "R") {
    zeroActive = false;
    zeroDiameter_mm = NAN;
    deltaD_um = 0.0f;
    Serial.println("ZERO eliminado");
  }
  else if (cmd == "H") {
    Serial.println("Z=poner ZERO | R=quitar ZERO | H=ayuda");
  }
}

// ============================================================
// SETUP
// ============================================================
void setup()
{
  Serial.begin(SERIAL_BAUD);
  Serial.setTimeout(100);
  delay(1200);

  Serial.println();
  Serial.println("==============================================");
  Serial.println(" DENDROMETRO FINAL - TX");
  Serial.println("==============================================");

  // I2C
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(I2C_FREQ);

  // ADS
  adsOK = ads.begin(ADS_ADDR, &Wire);
  if (!adsOK) {
    Serial.println("ADS1115: ERROR CRITICO");
    while (true) delay(1000);
  }
  ads.setGain(GAIN_ONE);
  ads.setDataRate(RATE_ADS1115_128SPS);
  Serial.println("ADS1115: OK");

  // TMP
  tmpOK = readTMP117(tempC);
  Serial.println(tmpOK ? "TMP117: OK" : "TMP117: ERROR");

  // RTC
  rtcOK = rtc.begin(&Wire);
  Serial.println(rtcOK ? "RTC: OK" : "RTC: ERROR");

  // OLED
  oledOK = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  Serial.println(oledOK ? "OLED: OK" : "OLED: ERROR");

  // SPI compartido
  SPI.begin(SPI_SCK, SPI_MISO, SPI_MOSI);

  pinMode(SD_CS, OUTPUT);
  pinMode(LORA_SS, OUTPUT);
  digitalWrite(SD_CS, HIGH);
  digitalWrite(LORA_SS, HIGH);

  // SD
  sdOK = SD.begin(SD_CS, SPI, 4000000);

  if (sdOK && !SD.exists("/dendro.csv")) {
    File f = SD.open("/dendro.csv", FILE_WRITE);
    if (f) {
      f.println("datetime,block,Tavg_C,RatioAvg,Davg_mm,DeltaD_um,SD_um,Bat_V,Bat_pct,Status");
      f.close();
    }
  }
  Serial.println(sdOK ? "microSD: OK" : "microSD: ERROR");

  // LoRa
  digitalWrite(SD_CS, HIGH);

  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);
  LoRa.setSPIFrequency(4000000);

  loraOK = LoRa.begin(LORA_FREQ);

  if (loraOK) {
    LoRa.setSpreadingFactor(7);
    LoRa.setSignalBandwidth(125E3);
    LoRa.setCodingRate4(5);
    LoRa.enableCrc();
    LoRa.setSyncWord(LORA_SYNC_WORD);
    LoRa.setTxPower(17);
  }

  Serial.println(loraOK ? "LoRa: OK 433MHz SF7 BW125 CR4/5 SW0x12" : "LoRa: ERROR");

  // Bateria
#if ENABLE_BATTERY
  analogReadResolution(12);
  analogSetPinAttenuation(BAT_PIN, ADC_11db);
  readBattery();
  Serial.println("Bateria ADC: ON");
#else
  Serial.println("Bateria ADC: OFF");
#endif

  // Modbus
  RS485Serial.begin(MODBUS_BAUD, SERIAL_8N1, RS485_RX, RS485_TX);
  mb.begin(&RS485Serial);
  mb.slave(MODBUS_ID);
  mb.addHreg(0, 0, 18);

  Serial.println("Modbus: ID=1 9600 8N1 HR0..17 mapa 1.10");
  Serial.println("Calibracion: D=32.554035-12.267597*(A2/A1)");
  Serial.println("kT experimental=0.119 um/C, compensacion OFF");
  Serial.println("Campo: 1 muestra/s, promedio+SD+LoRa+SD cada 60 muestras");
  Serial.println("Comandos: Z / R / H");
  Serial.println();

  tSample = millis() - SAMPLE_PERIOD_MS;
}

// ============================================================
// LOOP
// ============================================================
void loop()
{
  mb.task();
  handleSerialCommands();

  uint32_t now = millis();

  if (now - tSample >= SAMPLE_PERIOD_MS) {
    tSample = now;

    if (measureAll()) {
      updateModbus();
      updateOLED();
      printSerial();
      accumulateSample();

      if (finalizeAverage()) {
        printAverage();
        writeSDRecord();
        sendLoRaAverage();
      }
    } else {
      Serial.print("ERROR_MEDICION | Vexc=");
      Serial.print(vExc, 4);
      Serial.print(" | Direct=");
      Serial.println(vDirect, 4);
    }
  }

  delay(2);
}
