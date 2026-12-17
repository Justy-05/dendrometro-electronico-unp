# Dendrómetro electrónico de bajo costo

Sensor TT Electronics Model 404, adquisición con ESP32 y ADS1115, Modbus RTU RS485 y enlace LoRa a un receptor ESP32-C3 con Bluetooth LE.

Universidad Nacional de Piura · Facultad de Ciencias · Ingeniería Electrónica y Telecomunicaciones. Curso: Instrumentación Industrial – Unidad II: Medición de variables industriales.

Integrantes: Crisanto Checa Justy Jair, Ruiz Lupuche David Israel y Viera Cabezudo Aarón Eduardo.

## Estado del proyecto

El repositorio contiene el esquema, las caras F.Cu y B.Cu por separado, el firmware y los materiales de caracterización del instrumento. Hay cinco paquetes LoRa consecutivos observados en el celular. Esto verifica el enlace en esa prueba; quedan pendientes las pruebas de alcance, autonomía y estabilidad prolongada. No se ha ejecutado un ensayo en almendro.

La prueba histórica utilizó el RX diagnóstico v2. Por indicación del autor, el árbol actual contiene solamente `firmware/transmisor/dendrometro/dendrometro.ino` y `firmware/receptor/RX/RX.ino`. El RX entregado corresponde al terminal v3 previamente compilado y presenta los paquetes como texto organizado; su funcionamiento físico queda por confirmar. Ambos archivos se conservan sin cambios respecto a los entregados.

## Guía de reproducción

1. Revisar [conexiones y mapa Modbus](comunicaciones/modbus/mapa_registros.md), las [capturas de circuitos](hardware/pcb_tx/imagenes/README.md) y la [lista de materiales y costos](bom/COSTOS.md).
2. Elegir y cargar el [firmware de cada nodo](firmware/README.md). El archivo `firmware/transmisor/dendrometro/dendrometro.ino` es ahora el transmisor completo entregado por el autor.
3. Conectar el celular siguiendo la [guía de Serial Bluetooth Terminal](comunicaciones/ble/OPERACION_CELULAR.md).
4. Consultar la [evidencia y límites del enlace LoRa](comunicaciones/lora/VALIDACION_LORA.md).
5. Consultar los [resultados, datos y gráficas MATLAB](results/README.md).
6. Revisar los [planos mecánicos y las cotas pendientes](hardware/mecanica/README.md) antes de fabricar.

## Medición y calibración

La medición actual utiliza `ratio = A2 / A1`, donde A2 es el cursor directo y A1 la excitación. La ecuación obtenida es:

```text
D_mm = 32.5540351972 - 12.2675969460 × ratio
```

Sobre los 12 resúmenes de calibración: R² = 0.997854, RMSE = 0.161697 mm e histéresis máxima observada = 0.213983 mm. Son resultados del conjunto disponible, no una certificación de exactitud. La dispersión dentro de cada punto se analiza por separado.

La primera prueba comprueba la respuesta eléctrica del Model 404. El análisis térmico utiliza solamente la ventana estable identificada en los datos y no establece inmunidad térmica general; la compensación del firmware está desactivada. No se reconstruyen las muestras individuales de la calibración final que no están disponibles.

## Manual editable

El [manual HardwareX](docs/README.md) está disponible en formato Word.

## Materiales conservados

- [Simulaciones LTspice originales](hardware/ltspice/README.md).
- [Resultados MATLAB entregados por el autor](results/README.md): cinco gráficas, dos CSV y un Live Script. Sustituyen los scripts y resultados de MATLAB anteriores.
- Firmware inicial ADS1115 y variantes anteriores de RX: disponibles solamente en el historial Git.
- [Video proporcionado por el equipo](https://drive.google.com/file/d/1jHjx38-a_gF0szyOFwH00OkmpxvjwBh-/view?usp=drivesdk). Acceso no verificado.

Los archivos nativos de PCB no se incorporan: se publican las capturas y los PDF de cobre solicitados. Las cotas de agujeros, separadores y montaje completo siguen pendientes. Las guías de operación y validación complementan el manual.

[Visualización en Windows con Modbus Poll](comunicaciones/modbus/modbus_poll/README.md).

[PCB del receptor RX](hardware/pcb_rx/imagenes/README.md) — esquema y PDF de cobre inferior.
