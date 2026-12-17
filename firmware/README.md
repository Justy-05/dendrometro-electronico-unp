# Firmware y compilación

| Archivo | Función | Verificación disponible |
| --- | --- | --- |
| [dendrometro/dendrometro.ino](transmisor/dendrometro/dendrometro.ino) | TX ESP32: adquisición ADS1115/TMP117, calibración, OLED, RTC, SD, Modbus RTU y transmisión LoRa de promedio/SD de 60 muestras válidas. | Archivo entregado por el autor; idéntico al TX previamente incorporado. No recompilado en esta revisión. |
| [RX/RX.ino](receptor/RX/RX.ino) | RX ESP32-C3: recibe LoRa, organiza cada medición y la publica por BLE Nordic UART como DENDRO_RX. ALIVE solamente por Serial. | Archivo entregado como RX_lora/RX.ino; idéntico al RX terminal v3 previamente compilado. Validación física de esta presentación pendiente. |

Se incluyen solamente los dos sketches indicados por el autor. El firmware inicial ADS1115 y las variantes anteriores de RX se retiraron del árbol actual; permanecen en el historial Git.

Abrir cada `.ino` en su propia carpeta y seleccionar la placa correspondiente. La carpeta `RX` conserva el nombre del archivo `RX.ino` para que Arduino IDE lo abra directamente. Los archivos fuente se copiaron sin modificar su contenido.

## Receptor

Entorno verificado: ESP32 Arduino core **3.3.12**, NimBLE-Arduino **2.6.0**, placa ESP32C3 Dev Module, USB CDC On Boot activado. Instalar además la biblioteca LoRa de Sandeep Mistry. Las versiones restantes deben registrarse al reproducir el montaje.

```powershell
arduino-cli compile --fqbn esp32:esp32:esp32c3:CDCOnBoot=cdc firmware/receptor/RX
```

Las compilaciones ya realizadas finalizaron correctamente: v2 ocupa 595527 bytes de programa y v3 598689 bytes; ambos 23832 bytes de RAM estática. No confundir compilación con una prueba en hardware de v3.

BLE: nombre `DENDRO_RX`, servicio Nordic UART `6E400001-B5A3-F393-E0A9-E50E24DCCA9E`, característica TX `6E400003-B5A3-F393-E0A9-E50E24DCCA9E` con notificaciones, RX `6E400002-B5A3-F393-E0A9-E50E24DCCA9E` para escritura. El código usa `onSubscribe`; no depende de `getSubscribedCount`, ausente en la versión utilizada.

## Transmisor

Dependencias exactas: consultar los `#include` del sketch. Requiere Wire, SPI, SD, Adafruit ADS1X15, RTClib, Adafruit GFX/SSD1306, ModbusRTU y LoRa, además de sus dependencias. TMP117 se lee directamente mediante Wire; no requiere una biblioteca Adafruit TMP117. Confirmar placa ESP32 y las conexiones antes de cargar.

La medición local se obtiene aproximadamente cada segundo. Cada bloque de 60 muestras válidas genera promedio y SD muestral y se envía a SD/LoRa. En la prueba los paquetes tardaron aproximadamente 72–75 s entre sí: no asumir un período exacto de un minuto. `n` es el número de bloque, no el número de muestras.

`APPLY_THERMAL_COMP=false`. Revisar `ENABLE_BATTERY`: desactivarlo si no está instalado el divisor de batería previsto. `Bat=NA` indica dato no disponible. La orden de cero `Z` es volátil; no implica persistencia tras reinicio. Verificar el cero antes de interpretar `dD`.

## Parámetros comunes de radio

433 MHz; SF7; ancho de banda 125 kHz; codificación 4/5; CRC activado; sync word `0x12`. TX usa SPI 4 MHz y RX SPI 1 MHz; esa diferencia del bus local no impide la compatibilidad radio. En el Ra-02 se espera `RegVersion=0x12`: `0x00` indica que debe revisarse la comunicación SPI/alimentación, sin identificar por sí solo la causa.
