# Ver los datos completos en Android

1. Alimentar el transmisor y el receptor. Para utilizar la salida ordenada, cargar previamente [`firmware/RX/RX.ino`](../firmware/RX/RX.ino); esta versión fue compilada pero aún requiere confirmar su funcionamiento físico.
2. Desconectar `DENDRO_RX` en nRF Connect y cerrar su conexión. El terminal necesita conectarse al receptor.
3. Abrir **Serial Bluetooth Terminal**, de Kai Morich. Conceder los permisos de dispositivos cercanos/Bluetooth que solicite Android; versiones antiguas pueden requerir ubicación para buscar BLE.
4. Abrir el menú **Devices / Dispositivos**, seleccionar **Bluetooth LE** e iniciar **Scan / Buscar**. Elegir `DENDRO_RX`. Es BLE: no buscar únicamente dispositivos Bluetooth clásicos emparejados.
5. Si solicita un perfil, elegir **Nordic UART**. La app debe descubrir el servicio y activar las notificaciones de su característica TX.
6. Volver a **Terminal**. Si todavía figura desconectado, tocar el icono de conexión. Los textos aparecen en la zona central de recepción.
7. Esperar un bloque completo del transmisor: en la prueba fueron unos 72–75 segundos. La bienvenida confirma BLE; los valores del sensor solamente aparecen cuando llega un paquete LoRa.

El receptor transmite fragmentos cortos y el terminal los concatena. Con v3 cada paquete forma un bloque legible con diámetro, radio, delta, temperatura, SD, batería, bloque TX, estado, RSSI y SNR. Los mensajes ALIVE se envían únicamente al puerto Serial. Con v2 seguirán apareciendo ALIVE; cambiar de app no elimina mensajes enviados por el firmware.

Si los textos se presentan como hexadecimal, seleccionar visualización de texto. Mantener el salto de línea LF. El formato es texto, no un gráfico ni un archivo CSV automático. Guardar la recepción mediante la función de registro de la app si está disponible en su versión.

Si no aparece el dispositivo, desconectar otras apps, buscar otra vez y comprobar alimentación y arranque del receptor. Hubo un problema intermitente de arranque en la placa: medir 3.3 V sin carga variable no descarta reinicios. No modificar pistas sin confirmar continuidad y causa.
