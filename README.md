# Dendrómetro electrónico de bajo costo

**Adquisición digital, comunicación Modbus RTU RS485 y comunicación inalámbrica LoRa**

## Información académica

| Campo | Información |
| --- | --- |
| Proyecto | Dendrómetro electrónico de bajo costo con adquisición digital, comunicación Modbus RTU RS485 y comunicación inalámbrica LoRa |
| Curso | Instrumentación Industrial – Unidad II: Medición de variables industriales |
| Carrera | Ingeniería Electrónica y Telecomunicaciones |
| Universidad | Universidad Nacional de Piura |
| Facultad | Facultad de Ciencias |

### Integrantes

- Crisanto Checa Justy Jair
- Ruiz Lupuche David Israel
- Viera Cabezudo Aarón Eduardo

## Descripción del proyecto

El proyecto tiene como objetivo desarrollar un dendrómetro electrónico de bajo costo para medir variaciones dimensionales del tallo o tronco mediante un sensor de desplazamiento y una etapa de acondicionamiento analógico. El alcance del proyecto incluye adquisición y procesamiento digital de la señal, comunicación Modbus RTU sobre RS485 y comunicación inalámbrica LoRa.

Este avance contiene el firmware de prueba de adquisición y cálculo de posición con ADS1115, los esquemas de simulación del acondicionamiento analógico (AFE) en LTspice, el código de análisis y gráficas en MATLAB y el enlace al video proporcionado por el equipo. El informe está pendiente de incorporación. El firmware recibido no implementa Modbus RTU RS485 ni LoRa.

## Contenido del repositorio

```text
.
├── README.md
├── .gitignore
├── .gitattributes
├── firmware/
│   └── dendrometro/
│       └── dendrometro.ino
└── simulaciones/
    ├── ltspice/
    │   ├── README.md
    │   ├── AFE_Dendrometro_AC.asc
    │   ├── AFE_Dendrometro_DC.asc
    │   └── AFE_Dendrometro_TRAN.asc
    └── matlab/
        └── CODIGOS_PROYECTO_1.m
```

## Firmware

Archivo: [firmware/dendrometro/dendrometro.ino](firmware/dendrometro/dendrometro.ino).

El código recibido configura un ADS1115 en la dirección I²C `0x48`, con SDA en GPIO 21 y SCL en GPIO 22. Lee el voltaje del cursor en el canal A0 y el voltaje de excitación en A1, y calcula la posición porcentual como `100 × Vcursor / Vexc` cuando `Vexc > 0,1 V`; en caso contrario, muestra cero.

La salida por puerto serie usa 115200 baudios y muestra la lectura ADC del canal A0, ambos voltajes y la posición porcentual. El programa configura `GAIN_ONE` y `RATE_ADS1115_128SPS`, y añade una pausa de 500 ms al final de cada ciclo.

El sketch incluye `Wire.h` y `Adafruit_ADS1X15.h`. Se conserva el código original recibido; no se ha compilado ni probado en hardware en este avance. Las versiones de placa y bibliotecas, el montaje completo y las instrucciones de compilación quedan pendientes de confirmar con el equipo.

## Simulaciones

Los tres archivos originales se conservan sin modificaciones en [simulaciones/ltspice](simulaciones/ltspice/).

| Archivo | Análisis configurado | Finalidad |
| --- | --- | --- |
| [AFE_Dendrometro_DC.asc](simulaciones/ltspice/AFE_Dendrometro_DC.asc) | Punto de operación con cinco posiciones del sensor | Examinar las tensiones en SENSOR, BUFFER y ADC para posiciones de 0 %, 25 %, 50 %, 75 % y 100 %. |
| [AFE_Dendrometro_AC.asc](simulaciones/ltspice/AFE_Dendrometro_AC.asc) | Barrido AC de 0,01 a 100 Hz, con 100 puntos por década | Examinar la respuesta en frecuencia del acondicionamiento y del filtro. |
| [AFE_Dendrometro_TRAN.asc](simulaciones/ltspice/AFE_Dendrometro_TRAN.asc) | Transitorio de 120 s | Examinar la respuesta a un desplazamiento sinusoidal de 0,05 Hz. |

Consulta las [instrucciones de ejecución y las limitaciones del modelo](simulaciones/ltspice/README.md).

### MATLAB

Archivo: [simulaciones/matlab/CODIGOS_PROYECTO_1.m](simulaciones/matlab/CODIGOS_PROYECTO_1.m).

El archivo contiene secciones de cálculo y generación de gráficas del proyecto: transferencia ideal del sensor, respuesta en frecuencia del filtro RC, ajuste lineal de los datos experimentales incluidos, sensibilidad local, dispersión de mediciones y reconstrucciones teóricas de los análisis DC, AC y transitorio.

Para usarlo, abre el archivo en MATLAB y ejecuta la sección que quieras revisar. Las llamadas a `exportgraphics` guardan figuras PNG en la carpeta de trabajo actual. Algunas secciones ejecutan `clear`, `clc` y `close all`; guarda tu trabajo antes de ejecutarlas.

Se conserva el archivo original recibido, incluidos sus datos y salidas guardadas. No se ha ejecutado nuevamente en este avance. Las curvas calculadas a partir de modelos teóricos no sustituyen los resultados exportados directamente de LTspice.

## Video del proyecto

[Ver el video en Google Drive](https://drive.google.com/file/d/1jHjx38-a_gF0szyOFwH00OkmpxvjwBh-/view?usp=drivesdk)

Enlace proporcionado por el equipo. Su reproducción y los permisos de acceso no se han verificado en este avance.

## Estado de los entregables

- [x] Archivos fuente de simulación LTspice: DC, AC y transitorio.
- [x] Código MATLAB de análisis y generación de gráficas.
- [x] Descripción del proyecto, datos académicos e integrantes.
- [x] Archivo `.gitignore`.
- [x] Enlace al video.
- [x] Firmware de prueba de adquisición y cálculo de posición con ADS1115.
- [ ] Implementación de comunicaciones Modbus RTU RS485 y LoRa en el firmware.
- [ ] Instrucciones de compilación, conexiones y dependencias del firmware.
- [ ] Informe del proyecto.
- [ ] Resultados de simulación verificados y evidencias experimentales.

Los parámetros descritos corresponden a los archivos recibidos; no se presentan como resultados de una ejecución nueva de LTspice.
