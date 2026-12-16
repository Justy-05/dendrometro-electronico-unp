# Conexiones y Modbus

La tabla describe los pines del firmware actual; contrastar continuidad con la placa construida. Las capturas muestran el diseño recibido y no constituyen una revisión eléctrica completa.

| Señal | TX ESP32 | RX ESP32-C3 |
| --- | --- | --- |
| SPI SCK / MISO / MOSI | 18 / 19 / 23 | 4 / 5 / 6 |
| LoRa NSS / RST / DIO0 | 27 / 26 / 25 | 7 / 10 / 3 |
| I²C SDA / SCL | 21 / 22 | — |
| SD CS | 13 | — |
| RS485 RX / TX | 16 / 17 | — |
| Lectura batería | 34 | — |

I²C a 50 kHz: ADS1115 `0x49`, TMP117 `0x48`, DS3231 `0x68`, OLED `0x3C`. ADS1115: GAIN_ONE, ±4.096 V, 128 SPS, ocho conversiones por canal. A1 mide excitación; A2 mide cursor directo; A0 es diagnóstico del acondicionamiento.

Ra-02 funciona a 3.3 V. Mantener masa común. La arquitectura emplea batería 1S, elevación a 5 V y alimentación de 3.3 V; no unir entre sí salidas de reguladores distintos. El divisor previsto para GPIO34 es 100 kΩ / 100 kΩ y 100 nF desde batería. Revisar su conexión real: en las capturas existe una conexión a 5 V que debe contrastarse antes de interpretar carga de batería. No hay una curva validada de porcentaje.

## Modbus RTU

ID 1, 9600 baudios, 8N1, función 03. Direcciones indicadas como offsets base cero. Pares de registros de 32 bits: palabra alta primero. Para enteros con signo interpretar complemento a dos.

| Offset | Contenido |
| --- | --- |
| 0 | Estado / máscara de bits |
| 1 | Temperatura int16, °C × 100 |
| 2 | Excitación en mV |
| 3 | Tensión filtrada de diagnóstico en mV |
| 4–5 | Ratio uint32 × 10⁶ |
| 6 | Contador de muestras válidas, módulo 65536 |
| 7 | Año |
| 8 | Mes y día como MMDD |
| 9 | Hora y minuto como HHMM |
| 10–11 | Diámetro int32 en µm |
| 12–13 | Delta de diámetro int32 en µm |
| 14 | Contador de errores SD del TX actual |
| 15 | Versión de mapa: 110 |
| 16 | Batería en mV |
| 17 | Porcentaje de batería × 10 |

Las etiquetas antiguas de Modbus Poll pueden representar HR14 como booleano; el TX actual usa un contador. `0x007F` fue observado con batería no disponible; no interpretar el cero de batería como una medición de descarga.
