# Visualización con Modbus Poll

Descargar [el espacio de trabajo](Dendrometro_COM13.mbw) y [el perfil de registros](Dendrometro_COM13_Mapa111.mbp) en la misma carpeta. Abrir el espacio de trabajo desde Modbus Poll en Windows.

1. Conectar el adaptador USB–RS485 al transmisor y seleccionar el puerto asignado por Windows. COM13 es el puerto del equipo de la captura.
2. Usar Modbus RTU a 9600 baudios, 8 bits, sin paridad y 1 bit de parada. El equipo usa ID 1 y función de lectura 03.
3. Verificar que el contador de consultas aumente. Para guardar lecturas, activar el registro en Modbus Poll y elegir una ruta local.

El perfil corresponde al mapa **1.11** de la captura, con registros HR0 a HR14. El firmware TX publicado en el repositorio usa el mapa **1.10**, con otras posiciones. Para esa versión, configurar los registros según la [guía de conexiones y mapa Modbus](../mapa_registros.md).

![Visualización de registros en Modbus Poll](../capturas_modbus_poll/modbus_poll.png)
