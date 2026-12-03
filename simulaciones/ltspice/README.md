# Simulaciones del acondicionamiento analógico en LTspice

## Archivos y ejecución

1. Abre el archivo `.asc` que quieras evaluar en LTspice.
2. Comprueba que el símbolo y el modelo `Opamps\UniversalOpamp2` estén disponibles en tu instalación.
3. Ejecuta la simulación con **Run**.
4. Examina los nodos `SENSOR`, `BUFFER` y `ADC` en el visor de resultados.
5. Para las mediciones `.meas`, consulta el registro de simulación (**SPICE Error Log**).

Los archivos recibidos no contienen directivas `.include` o `.lib` hacia modelos externos. No se han ejecutado nuevamente en este avance, por lo que la compatibilidad con la instalación del evaluador y los resultados deben comprobarse al abrirlos.

## Circuito representado

Según los componentes y las anotaciones de los esquemas:

- Sensor: potenciómetro lineal de 10 kΩ, identificado como TT Electronics 404R10KL1.0, con carrera de 12,7 mm y excitación de 3,3 V.
- Relación ideal indicada: `V(SENSOR) = 3,3 × x / 12,7`, con `x` en mm.
- Buffer: seguidor de tensión representado mediante `UniversalOpamp2`; las anotaciones lo asocian con un canal del MCP6002.
- Parámetros del modelo genérico: `Avol=100k`, `GBW=1Meg`, `Slew=600k`, `Ilimit=20m`, `Rail=0.035`, `Vos=0`, `Rin=1G`.
- Filtro: resistencia de 10 kΩ y condensador de 22 µF.
- Carga de prueba: resistencia `RADC` de 10 MΩ.
- Nodo `ADC`: salida analógica destinada a la adquisición; no representa una simulación digital del ADS1115.

El valor nominal teórico del filtro sin considerar la carga es `fc = 1/(2πRC) ≈ 0,723 Hz`, con `RC = 0,22 s`. Es un cálculo de referencia y no una medición obtenida de estas simulaciones.

## Análisis DC

Archivo: `AFE_Dendrometro_DC.asc`.

```spice
.param pos=0.5
.step param pos list 0 0.25 0.5 0.75 1
.op
```

`pos` es la posición normalizada del cursor y `x = 12,7 × pos` mm. Las resistencias del potenciómetro usan un mínimo de 1 mΩ para evitar resistencias nulas en los extremos. Se definen mediciones de `V(SENSOR)`, `V(BUFFER)` y `V(ADC)`.

## Análisis AC

Archivo: `AFE_Dendrometro_AC.asc`.

```spice
.ac dec 100 0.01 100
```

La fuente de excitación tiene valor DC de 3,3 V y amplitud AC de 1 V; el divisor utiliza dos resistencias de 5 kΩ. Para estudiar el filtro, representa `V(ADC)/V(BUFFER)`, su magnitud y su fase. Este análisis corresponde a una perturbación eléctrica de pequeña señal alrededor del punto de operación.

## Análisis transitorio

Archivo: `AFE_Dendrometro_TRAN.asc`.

```spice
.tran 0 120 0 0.1
.options plotwinsize=0
```

Las resistencias variables representan la posición:

```text
pos(t) = 0,5 + 0,1 × sen(2π × 0,05 × t)
x(t) = 6,35 + 1,27 × sen(2π × 0,05 × t) mm
```

La simulación abarca 120 s y limita el paso temporal máximo a 0,1 s. Las directivas `.meas` buscan los valores mínimo y máximo de `V(ADC)` entre 40 y 120 s.

## Alcance y limitaciones

`UniversalOpamp2` es un modelo genérico parametrizado; no es el macromodelo oficial del MCP6002. La carga `RADC=10Meg` es una aproximación de prueba y no reproduce el comportamiento completo del ADS1115. Los comentarios de los esquemas remiten a un archivo «LEEME» que no se recibió; esta documentación describe únicamente los archivos disponibles.

Estos esquemas se limitan al acondicionamiento analógico. No simulan el firmware, la conversión digital, Modbus RTU, el transceptor RS485 ni el enlace LoRa.

Los originales `.asc` se conservan byte a byte. Los archivos de ejecución regenerables se excluyen mediante el `.gitignore` de la raíz. Las capturas y resultados que se usen como evidencia pueden guardarse posteriormente en una carpeta `evidencias/`.
