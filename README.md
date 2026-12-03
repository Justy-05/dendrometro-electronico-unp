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

Este primer avance contiene los esquemas de simulación del acondicionamiento analógico (AFE) en LTspice y el enlace al video proporcionado por el equipo. El firmware de adquisición y procesamiento y el informe se incorporarán cuando estén disponibles; este repositorio todavía no acredita la implementación ni la validación de las comunicaciones.

## Contenido del repositorio

```text
.
├── README.md
├── .gitignore
├── .gitattributes
└── simulaciones/
    └── ltspice/
        ├── README.md
        ├── AFE_Dendrometro_AC.asc
        ├── AFE_Dendrometro_DC.asc
        └── AFE_Dendrometro_TRAN.asc
```

## Simulaciones

Los tres archivos originales se conservan sin modificaciones en [simulaciones/ltspice](simulaciones/ltspice/).

| Archivo | Análisis configurado | Finalidad |
| --- | --- | --- |
| [AFE_Dendrometro_DC.asc](simulaciones/ltspice/AFE_Dendrometro_DC.asc) | Punto de operación con cinco posiciones del sensor | Examinar las tensiones en SENSOR, BUFFER y ADC para posiciones de 0 %, 25 %, 50 %, 75 % y 100 %. |
| [AFE_Dendrometro_AC.asc](simulaciones/ltspice/AFE_Dendrometro_AC.asc) | Barrido AC de 0,01 a 100 Hz, con 100 puntos por década | Examinar la respuesta en frecuencia del acondicionamiento y del filtro. |
| [AFE_Dendrometro_TRAN.asc](simulaciones/ltspice/AFE_Dendrometro_TRAN.asc) | Transitorio de 120 s | Examinar la respuesta a un desplazamiento sinusoidal de 0,05 Hz. |

Consulta las [instrucciones de ejecución y las limitaciones del modelo](simulaciones/ltspice/README.md).

## Video del proyecto

[Ver el video en Google Drive](https://drive.google.com/file/d/1jHjx38-a_gF0szyOFwH00OkmpxvjwBh-/view?usp=drivesdk)

Enlace proporcionado por el equipo. Su reproducción y los permisos de acceso no se han verificado en este avance.

## Estado de los entregables

- [x] Archivos fuente de simulación LTspice: DC, AC y transitorio.
- [x] Descripción del proyecto, datos académicos e integrantes.
- [x] Archivo `.gitignore`.
- [x] Enlace al video.
- [ ] Firmware de adquisición y procesamiento.
- [ ] Instrucciones de compilación, conexiones y dependencias del firmware.
- [ ] Informe del proyecto.
- [ ] Resultados de simulación verificados y evidencias experimentales.

Los parámetros descritos corresponden a los archivos recibidos; no se presentan como resultados de una ejecución nueva de LTspice.
