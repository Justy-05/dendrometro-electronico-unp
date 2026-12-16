# Lista de materiales y costos

[Lista de materiales y precios](BOM_costos_por_completar.csv) · [Excel de origen](BOM_Dendrometro.xlsx).

Los importes se expresan en soles peruanos (PEN). El CSV incorpora los precios del Excel y las correcciones indicadas por el autor: fusible S/ 0.50, conjunto de dos PCB S/ 34.50 y base completa S/ 30.00. El Excel se conserva como fuente original; para los importes del proyecto consultar el CSV y este resumen.

## Desglose del presupuesto

| Componente | Cantidad | Precio unitario (S/) | Importe (S/) |
| --- | ---: | ---: | ---: |
| Linear displacement sensor — TT Electronics Model 404 / 404R10KL1.0 | 1 pc | 86.47 | 86.47 |
| Operational amplifier — MCP6002, DIP-8 | 1 pc | 6.00 | 6.00 |
| ADC module — ADS1115 | 1 pc | 25.00 | 25.00 |
| Microcontroller board — ESP32 DevKit, 38 pins | 1 pc | 30.00 | 30.00 |
| Temperature sensor — TMP117 module | 1 pc | 39.65 | 39.65 |
| Real-time clock — DS3231 module, without battery | 1 pc | 10.36 | 10.36 |
| RTC backup cell — CR2032 | 1 pc | 3.00 | 3.00 |
| OLED display — SSD1306, 0.96 in, 128 × 64 | 1 pc | 6.90 | 6.90 |
| microSD reader — SPI module | 1 pc | 6.90 | 6.90 |
| microSD card — 16 GB | 1 pc | 32.00 | 32.00 |
| RS485 module — MAX3485, TTL–RS485 | 1 pc | 5.19 | 5.19 |
| LoRa radio with antenna — RA-02 / SX1278 433 MHz, radio + antenna | 2 set | 16.69 | 33.38 |
| Battery — 18650 Li-ion, 3.7 V | 1 pc | 7.00 | 7.00 |
| Charging and boost assembly — Li-ion charging and DC-DC module | 1 set | 3.92 | 3.92 |
| Buck converter — MP1584EN | 1 pc | 5.90 | 5.90 |
| Battery holder — Single 18650 | 1 pc | 1.50 | 1.50 |
| Fuse holder — 5 × 20 mm | 1 pc | 7.50 | 7.50 |
| Diode — 1N5408 | 1 pc | 0.50 | 0.50 |
| Indicator LEDs — Indicator LEDs | 3 pc | 0.30 | 0.90 |
| Resistor — 10 kΩ | 1 pc | 0.10 | 0.10 |
| Resistor — 100 kΩ | 2 pc | 0.10 | 0.20 |
| Resistor — 1 kΩ; LED current limiting | 3 pc | 0.10 | 0.30 |
| Capacitor — 100 nF | 4 pc | 0.40 | 1.60 |
| Capacitor — 10 µF | 1 pc | 0.40 | 0.40 |
| Capacitor — 47 µF | 1 pc | 0.40 | 0.40 |
| Terminal blocks — 3 positions; Model 404 and TMP117 connections | 3 pc | 1.50 | 4.50 |
| Battery connector — 2 positions | 1 pc | 1.80 | 1.80 |
| Conjunto de dos PCB de fabricación propia — PCB del transmisor y PCB del receptor; fabricadas por los autores con materiales comprados en Piura | 1 set | 34.50 | 34.50 |
| Microcontroller board — ESP32-C3 SuperMini | 1 pc | 25.00 | 25.00 |
| Capacitor — 100 nF | 1 pc | 0.40 | 0.40 |
| Capacitor — 47 µF | 1 pc | 0.40 | 0.40 |
| Base mecánica de fabricación propia — Base y soporte de acero con pernos y abrazaderas; fabricados por los autores con materiales comprados en Piura | 1 set | 30.00 | 30.00 |
| Electronics enclosure — Electronics enclosure | 1 pc | 14.50 | 14.50 |
| Sensor interconnection cable — Sensor interconnection cable | 1 set | 9.80 | 9.80 |
| USB–RS485 adapter — Adaptador USB–RS485 para PC; incluido en el presupuesto | 1 pc | 9.19 | 9.19 |
| Fusible — Cartucho 5 × 20 mm; corriente nominal por confirmar | 1 pc | 0.50 | 0.50 |
| **TOTAL DEL PRESUPUESTO** | | | **445.66** |

La base y las dos PCB fueron fabricadas por los autores con materiales comprados en Piura. Los S/ 34.50 corresponden al conjunto de ambas PCB (transmisor y receptor); no se suma un costo separado por la PCB del receptor. El adaptador USB–RS485 forma parte del presupuesto total. Los S/ 30.00 de la base incluyen el soporte, los pernos y las abrazaderas. El fusible se compró en Piura por S/ 0.50; el portafusible permanece como partida separada.

No se utilizó el condensador de sensado de batería: se retiró esa partida del presupuesto. Se conservan los condensadores de desacoplo y filtrado que sí aparecen en la lista. Los conjuntos RA-02 incluyen sus antenas y no se duplican sus costos.

Las partidas listadas tienen precio. Falta registrar la corriente nominal del fusible. La mano de obra propia no tiene un importe separado. El proveedor, la base del precio y las referencias de las demás partidas se conservan como fueron proporcionados; no se verificó nuevamente la vigencia de las cotizaciones o enlaces.

La hoja Summary del Excel original contiene una cotización de flete y arancel de 89.36 PEN para envío a Estados Unidos. Ese importe se excluye de los totales de esta página y no se presenta como transporte a Perú. Los totales de la hoja original no incluyen las correcciones posteriores del autor.
