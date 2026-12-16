# Resultados experimentales y análisis MATLAB

Esta carpeta sustituye los archivos, resultados y gráficas anteriores de MATLAB. Los ocho archivos originales fueron proporcionados por el autor y se conservan sin modificar. Contiene datos experimentales y su análisis; las simulaciones de circuito permanecen en [LTspice](../simulaciones/ltspice/README.md).

## Archivos de datos y código

| Archivo | Descripción |
| --- | --- |
| [calibracion_dendrometro.csv](calibracion_dendrometro.csv) | Doce resúmenes de calibración: seis diámetros de referencia en ascenso (A) y descenso (D), con temperatura, excitación, cursor directo, ratio, SD del ratio y señales de diagnóstico. |
| [deriva_termica_estable.csv](deriva_termica_estable.csv) | Treinta y ocho registros del tramo térmico seleccionado como estable, índices N=133–170. Incluye tiempo, temperatura, tensiones, ratio, diámetro y variaciones. No contiene el ensayo térmico completo. |
| [graficas.mlx](graficas.mlx) | MATLAB Live Script: ajuste lineal, error, sensibilidad, histéresis, repetibilidad de corto plazo y deriva térmica. Lee los dos CSV de esta carpeta y exporta las cinco imágenes que se muestran debajo. |

## Ejecutar en MATLAB

1. Descargar la carpeta completa manteniendo juntos el `.mlx` y ambos CSV.
2. En MATLAB, seleccionar esta carpeta como **Current Folder** (carpeta actual).
3. Abrir `graficas.mlx` y pulsar **Run / Ejecutar**. El script comienza con `clear`, `clc` y `close all`; guardar el trabajo abierto previamente.
4. Consultar las métricas en la salida del Live Script. Las llamadas `exportgraphics` generan PNG a 300 ppp en la carpeta actual y pueden sobrescribir las imágenes incluidas.

El archivo recibido se inspeccionó para documentar sus operaciones; no se ejecutó nuevamente en esta sustitución. Utiliza `readtable`, `polyfit` y `exportgraphics`; la versión de MATLAB usada para crear este `.mlx` no fue declarada.

## Gráficas y descripción

### 1. Calibración lineal

![Calibración lineal](01_calibracion_lineal.png)

Relaciona el ratio `Vdirect/Vexc` con el diámetro de referencia. El ajuste mostrado es `D(mm) = -12.2676 × Ratio + 32.5540`, con R² ≈ 0.99785. La pendiente negativa corresponde a la orientación del sensor en este montaje. El ajuste se obtiene de los doce resúmenes disponibles.

### 2. Error de calibración

![Error de calibración](02_error_calibracion.png)

Muestra `Dcalculado − Dreferencia` en micrómetros para cada punto, incluidos ascenso y descenso. Permite observar el signo y distribución de los residuos. El error absoluto máximo del ajuste es aproximadamente 271.5 µm; un R² alto no elimina estos residuos.

### 3. Sensibilidad

![Sensibilidad](03_sensibilidad.png)

Representa el voltaje directo frente al diámetro y su ajuste lineal. La sensibilidad mostrada es aproximadamente **−267.95 mV/mm**. Corresponde a la pendiente voltaje/diámetro de este conjunto, distinta de la pendiente diámetro/ratio de la ecuación de calibración.

### 4. Histéresis

![Histéresis ascendente y descendente](04_histeresis.png)

Compara las respuestas de ascenso y descenso al mismo diámetro de referencia. El script transforma la diferencia absoluta de ratio mediante la pendiente de calibración. La máxima separación observada es aproximadamente **214 µm**, dentro del único ciclo disponible.

### 5. Deriva térmica del tramo estable

![Deriva térmica](06_deriva_termica.png)

Muestra la variación de diámetro respecto a su media frente a la temperatura, únicamente en los 38 registros seleccionados. El ajuste indica **kT ≈ 0.119 µm/°C**, con **R² ≈ 0.0858**, una correlación baja. No demuestra ausencia de deriva en otras condiciones ni justifica una corrección general. En el TX la compensación está desactivada mediante `APPLY_THERMAL_COMP=false`; el coeficiente experimental sigue almacenado en el código.

## Repetibilidad y alcance

El Live Script también calcula y muestra una figura de repetibilidad de corto plazo a partir de `SD_ratio`, pero esa sección no contiene `exportgraphics` y no se entregó un PNG `05`. Se mantiene la numeración original, sin inventar una imagen faltante. La SD equivalente describe dispersión dentro de los puntos; no equivale a exactitud absoluta ni a repetibilidad entre campañas independientes.

Las SD de calibración provienen de resúmenes de 20 lecturas por punto; esas muestras individuales no están incluidas. Los datos corresponden a caracterización del instrumento y no a una prueba en almendro.
