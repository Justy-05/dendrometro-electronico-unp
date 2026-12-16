# Circuito y PCB actualizados

Capturas exportadas el 16 de diciembre de 2026 desde `PCB_DENDROMETRO.kicad_sch` y `PCB_DENDROMETRO.kicad_pcb` de la nueva carpeta entregada por el autor. Sustituyen las ocho imágenes anteriores. Los archivos KiCad originales se mantienen sin modificar y no se publican; se conserva la indicación de subir solamente capturas.

## Esquema general

![Esquema general](01_esquema_general.png)

Vista completa del nodo transmisor: alimentación, adquisición y comunicaciones.

## Protección y alimentación

![Protección y alimentación](02_proteccion_y_alimentacion.png)

Conector de batería, fusible, diodo, indicadores y módulos J5019 y MP1584EN del diseño actualizado.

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

## PCB con capas combinadas

![PCB con capas combinadas](07_PCB_vista_conjunta.png)

F.Cu, B.Cu, F.SilkS y Edge.Cuts; orientación del archivo, sin espejo. Permite identificar distribución y trazado.

## Cobre inferior

![Cobre inferior](08_PCB_cara_BCu.png)

B.Cu y Edge.Cuts, sin espejo. Imagen documental, sin escala de fabricación garantizada.

## Alcance

Las vistas documentan el diseño recibido. No se ejecutó una validación ERC/DRC ni una prueba física nueva, y no se alteraron conexiones ni se rellenaron zonas. No fabricar a partir del PNG o de su reproducción en Word. La nueva carpeta corresponde al nodo ESP32 principal; no contiene un proyecto independiente del receptor ESP32-C3.

Las ocho imágenes también se reemplazaron dentro del manual editable; el resto del manual conserva su estado documental previo. Los hashes de los archivos fuente y de las capturas se registran en [PROCEDENCIA.json](PROCEDENCIA.json).
