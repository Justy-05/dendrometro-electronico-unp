#include <Arduino.h>
#include <SPI.h>
#include <LoRa.h>
#include <NimBLEDevice.h>

// ESP32-C3. No cambia el pinout de la PCB.
constexpr int SCK_PIN=4, MISO_PIN=5, MOSI_PIN=6, CS_PIN=7, RST_PIN=10, DIO_PIN=3;
constexpr uint32_t SPI_HZ=1000000; // Margen adicional para pistas/cables.
constexpr char SERVICE[]="6E400001-B5A3-F393-E0A9-E50E24DCCA9E";
constexpr char TX_UUID[]="6E400003-B5A3-F393-E0A9-E50E24DCCA9E";
constexpr char RX_UUID[]="6E400002-B5A3-F393-E0A9-E50E24DCCA9E";
NimBLEServer* server=nullptr;
NimBLECharacteristic* tx=nullptr;
volatile bool notifySubscribed=false;
class TxCallbacks : public NimBLECharacteristicCallbacks {
  void onSubscribe(NimBLECharacteristic*, NimBLEConnInfo&, uint16_t value) override {
    notifySubscribed=(value & 1)!=0;
  }
} txCallbacks;
class ConnectionCallbacks : public NimBLEServerCallbacks {
  void onDisconnect(NimBLEServer*, NimBLEConnInfo&, int) override {
    notifySubscribed=false;
  }
} connectionCallbacks;
bool radioOK=false;
uint32_t aliveAt=0, retryAt=0, packets=0, notifyFailures=0;
bool lastConnected=false, lastSubscribed=false;
uint8_t versionRegister=0;

uint8_t readRadioVersion() {
  SPI.beginTransaction(SPISettings(SPI_HZ,MSBFIRST,SPI_MODE0));
  digitalWrite(CS_PIN,LOW);
  SPI.transfer(0x42 & 0x7f);
  uint8_t value=SPI.transfer(0);
  digitalWrite(CS_PIN,HIGH);
  SPI.endTransaction();
  return value;
}

void publish(const String& line) {
  Serial.println(line);
  if (!tx || !server || server->getConnectedCount()==0 || !notifySubscribed) return;
  String framed=line+"\n";
  // Compatible con ATT MTU 23. nRF muestra una notificacion por fragmento.
  for(size_t pos=0;pos<framed.length();pos+=18) {
    if(server->getConnectedCount()==0 || !notifySubscribed) break;
    String chunk=framed.substring(pos,pos+18);
    tx->setValue(chunk.c_str());
    if(!tx->notify()) { ++notifyFailures; Serial.println("BLE notify: ERROR"); break; }
    delay(20);
  }
}

void startRadio() {
  retryAt=millis();
  digitalWrite(RST_PIN,LOW); delay(10);
  digitalWrite(RST_PIN,HIGH); delay(20);
  versionRegister=readRadioVersion();
  Serial.printf("SPI RegVersion=0x%02X (esperado 0x12)\n",versionRegister);
  LoRa.setPins(CS_PIN,RST_PIN,DIO_PIN);
  LoRa.setSPIFrequency(SPI_HZ);
  radioOK=LoRa.begin(433E6);
  if(radioOK) {
    LoRa.setSpreadingFactor(7);
    LoRa.setSignalBandwidth(125E3);
    LoRa.setCodingRate4(5);
    LoRa.setSyncWord(0x12);
    LoRa.enableCrc();
    LoRa.receive();
    publish("LORA OK | 433 SF7 BW125 CR4/5 CRC SW12");
  } else {
    publish("LORA ERROR | RegVersion=0x"+String(versionRegister,HEX));
  }
}

String field(const String& packet,const char* key) {
  String marker=String(",")+key+"=";
  int at=packet.indexOf(marker);
  if(at<0) return "NA";
  int start=at+marker.length(), end=packet.indexOf(',',start);
  return end<0 ? packet.substring(start) : packet.substring(start,end);
}
String formatPacket(const String& packet,uint32_t number,int rssi,float snr) {
  if(!packet.startsWith("AVG,")) return "RX #"+String(number)+" | "+packet;
  String text="\n--- MEDICION #"+String(number)+" ---\n";
  text+="Diametro: "+field(packet,"D")+" mm\n";
  text+="Radio: "+field(packet,"R")+" mm\n";
  text+="Variacion: "+field(packet,"dD")+" um (ver ZERO)\n";
  text+="Temperatura: "+field(packet,"T")+" C\n";
  text+="Dispersion SD: "+field(packet,"SD")+" um\n";
  String battery=field(packet,"Bat");
  text+= battery=="NA" ? String("Bateria: no disponible\n") : "Bateria: "+battery+" V\n";
  text+="Bloque TX: "+field(packet,"n")+" | Estado: "+field(packet,"st")+"\n";
  text+="RSSI: "+String(rssi)+" dBm | SNR: "+String(snr,1)+" dB\n";
  return text;
}

void setup() {
  Serial.begin(115200); delay(1500);
  Serial.println("DENDRO RX TERMINAL v3 | Serial OK");
  NimBLEDevice::init("DENDRO_RX");
  server=NimBLEDevice::createServer();
  server->setCallbacks(&connectionCallbacks); server->advertiseOnDisconnect(true);
  auto* service=server->createService(SERVICE);
  tx=service->createCharacteristic(TX_UUID,NIMBLE_PROPERTY::READ | NIMBLE_PROPERTY::NOTIFY);
  service->createCharacteristic(RX_UUID,NIMBLE_PROPERTY::WRITE | NIMBLE_PROPERTY::WRITE_NR);
  tx->setCallbacks(&txCallbacks); tx->setValue("DENDRO RX TERMINAL v3");
  service->start();
  auto* adv=NimBLEDevice::getAdvertising();
  // Anuncio pequeno con nombre. El servicio se descubre tras conectar.
  adv->setName("DENDRO_RX");
  adv->enableScanResponse(true);
  Serial.println(adv->start()?"ADV START OK":"ADV START ERROR");
  SPI.begin(SCK_PIN,MISO_PIN,MOSI_PIN,CS_PIN);
  pinMode(CS_PIN,OUTPUT); digitalWrite(CS_PIN,HIGH);
  pinMode(RST_PIN,OUTPUT); digitalWrite(RST_PIN,HIGH);
  startRadio();
}

void loop() {
  bool connected=server->getConnectedCount()>0;
  bool subscribed=notifySubscribed;
  if(connected!=lastConnected || subscribed!=lastSubscribed) {
    Serial.printf("BLE conectado=%d Notify=%d\n",connected,subscribed);
    lastConnected=connected; lastSubscribed=subscribed;
    if(subscribed) publish("DENDRO_RX conectado. Esperando el siguiente promedio LoRa...");
  }
  if(radioOK) {
    int size=LoRa.parsePacket();
    if(size>0) {
      String payload; payload.reserve(255);
      while(LoRa.available()) payload+=(char)LoRa.read();
      int rssi=LoRa.packetRssi(); float snr=LoRa.packetSnr();
      ++packets;
      LoRa.receive();
      publish(formatPacket(payload,packets,rssi,snr));
    }
  } else if(millis()-retryAt>=10000) startRadio();
  if(millis()-aliveAt>=5000) {
    aliveAt=millis();
    Serial.println("ALIVE | CON="+String(connected)+" NOTIFY="+String(subscribed)+" LORA="+(radioOK?String("OK"):String("ERROR"))+" RX="+String(packets)+" BLEerr="+String(notifyFailures));
    if(!connected && !NimBLEDevice::getAdvertising()->isAdvertising())
      Serial.println(NimBLEDevice::getAdvertising()->start()?"ADV RESTART OK":"ADV RESTART ERROR");
  }
  delay(2);
}

