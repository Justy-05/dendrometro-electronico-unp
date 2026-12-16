# Evidencia de recepción LoRa y BLE

Fuente: registro de nRF Connect proporcionado por el autor, fechado el 15 de diciembre de 2026. Se transcriben los cinco paquetes completos, sin publicar la dirección MAC del dispositivo. La fecha/hora es la del registro del celular, no una marca de adquisición del transmisor. Ver [CSV](../analisis/datos/recepcion_lora_2026-12-15.csv).

| Hora celular | Bloque | D (mm) | SD (µm) | RSSI (dBm) | SNR (dB) |
| --- | --- | --- | --- | --- | --- |
| 23:40:57.451 | 1 | 20.509 | 720.1 | -71 | 9.5 |
| 23:42:09.785 | 2 | 20.287 | 0.1 | -69 | 12.0 |
| 23:43:22.837 | 3 | 20.287 | 0.1 | -71 | 9.8 |
| 23:44:37.713 | 4 | 20.396 | 409.4 | -73 | 10.3 |
| 23:45:53.116 | 5 | 20.287 | 0.1 | -72 | 9.5 |

Todos indican `Bat=NA` y `st=127`. El autor confirmó que movía el sensor durante esta prueba; la SD elevada de algunos bloques debe interpretarse con ese contexto. Una SD baja durante un bloque no equivale a exactitud de 0.1 µm.

Se observa la secuencia 1–5 sin saltos en este fragmento. No se midió tasa de pérdida general, alcance máximo ni autonomía. La recepción confirma el recorrido TX → LoRa → RX → BLE → celular en esas condiciones. El problema previo de arranque intermitente del receptor en la placa requiere seguimiento.

`CON=1 NOTIFY=1 LORA=OK RX=0` solo confirma BLE suscrito y radio inicializado; el contador RX debe aumentar al recibir. Los fragmentos de nRF Connect corresponden a notificaciones BLE; un terminal los concatena. El firmware terminal v3 elimina ALIVE del flujo BLE y organiza cada paquete, pero su validación física sigue pendiente.
