# Circuito y PCB

Esquema del nodo transmisor y vistas de cada cara de cobre. Las imágenes del esquema proceden de `PCB_DENDROMETRO.kicad_sch`; las caras F.Cu y B.Cu proceden de los PDF entregados por el autor. Se incluyen ambos PDF por separado para su consulta y descarga.

## Esquema general

![Esquema general](01_esquema_general.png)

Vista completa del nodo transmisor: alimentación, adquisición y comunicaciones.

## Protección y alimentación

![Protección y alimentación](02_proteccion_y_alimentacion.png)

Conector de batería, fusible, diodo, indicadores y módulos J5019 y MP1584EN del circuito.

## Acondicionamiento

![Acondicionamiento](03_acondicionamiento.png)

Model 404, MCP6002 y filtro RC de 10 kΩ y 10 µF. El cálculo principal del firmware usa el cursor directo.

## ESP32 y ADS1115

![ESP32 y ADS1115](04_ESP32_y_ADS1115.png)

Asignación de señales, alimentación y divisor de 100 kΩ / 100 kΩ hacia GPIO34. El esquema dibuja la entrada del divisor en 5 V; no representa directamente la tensión de una batería 1S.

## Periféricos

![Periféricos](05_TMP117_RTC_OLED_RS485.png)

Conectores TMP117, DS3231, OLED y módulo RS485.

## microSD y LoRa

![microSD y LoRa](06_microSD_y_LoRa.png)

Bus SPI compartido, selecciones de chip y Ra-02 con condensadores de 100 nF y 47 µF.

## Cobre superior F.Cu

![Cobre superior F.Cu](07_PCB_cara_FCu.png)

Cara superior de cobre, con sus pistas y pads. [Consultar o descargar el PDF F.Cu](PCB_DENDROMETRO-F_Cu.pdf).

## Cobre inferior B.Cu

![Cobre inferior B.Cu](08_PCB_cara_BCu.png)

Cara inferior de cobre, con sus pistas, pads y zonas. [Consultar o descargar el PDF B.Cu](PCB_DENDROMETRO-B_Cu.pdf).

Las imágenes reproducen cada PDF por separado, conservando su orientación y colores. Para imprimir, utilizar el PDF correspondiente y comprobar escala y orientación según el proceso de fabricación.

## Alcance

Las vistas documentan el diseño recibido. No se ejecutó una validación ERC/DRC ni una prueba física nueva, y no se alteraron conexiones ni se rellenaron zonas. No fabricar a partir del PNG o de su reproducción en Word. El proyecto corresponde al nodo ESP32 principal; no contiene un proyecto independiente del receptor ESP32-C3.

El manual editable incluye las mismas vistas del esquema y de las dos caras de cobre. Los hashes de los archivos fuente y de las capturas se registran en [PROCEDENCIA.json](PROCEDENCIA.json).
