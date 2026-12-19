# Evidencias del dendrómetro

## Video de funcionamiento

- [Ver el video en Google Drive](https://drive.google.com/file/d/1bVFDz3kVkpjcL5ZzivvbdusFZ6EczgSU/view?usp=drive_link)
- [Descargar el MP4 desde GitHub](https://raw.githubusercontent.com/Justy-05/dendrometro-electronico-unp/main/evidencias/funcionamiento_dendrometro.mp4)

La grabación dura 1 min 22 s. Al comienzo se ve el soporte del sensor montado en una rama. Hacia los 25 s se observa la pantalla OLED del transmisor, cerca de los 50 s se ven registros en Modbus Poll y alrededor de los 75 s aparece la terminal Bluetooth en el celular. El video documenta el montaje y la visualización de lecturas durante esa demostración.

## Demostración del análisis en MATLAB

- [Datos simulados en formato microSD](almendro_SIMULADO_microSD_4h.csv)
- [Live Script para graficar el cambio de diámetro](almendro.mlx)

El CSV contiene 990 registros simulados. Los tres primeros días representan condiciones con lluvia y los dos últimos, sin lluvia. La serie sirve para mostrar cómo se procesarían las lecturas del diámetro en MATLAB.

Descargar el CSV y el Live Script en la misma carpeta. Abrir almendro.mlx en MATLAB y ejecutar. Si MATLAB pide un archivo, seleccionar almendro_SIMULADO_microSD_4h.csv.
