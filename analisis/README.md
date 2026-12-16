# Datos y análisis reproducible

Desde MATLAB R2021a ejecutar `run('analisis/matlab/analisis_dendrometro.m')` desde la raíz del repositorio. El script resuelve sus rutas desde su propia ubicación, lee `datos` y genera ocho figuras PNG/PDF en `figuras`. Se incluyen las salidas ya generadas y el registro de validación `matlab/validacion_R2021a.txt`. No requiere Statistics Toolbox.

- `prueba1_model404.csv`: 70 lecturas, siete posiciones manuales. Solo verificación eléctrica inicial del sensor.
- `calibracion_final.csv`: 12 resúmenes, seis referencias entre 20.23 y 30.20 mm, un ciclo ascendente/descendente. Las 20 muestras individuales declaradas por punto no están disponibles; no se generan sustitutos.
- `ensayo_termico_completo.csv`: 179 lecturas; la máscara identifica 38 lecturas (133–170) elegidas después del ensayo por excitación estable. Pendiente una prueba controlada independiente.
- `*_fuente.txt`: transcripciones de los datos proporcionados. Los CSV de resultados y métricas se derivan de esos datos.
- `plantilla_almendro_sin_mediciones.csv`: vacía, para futuro ensayo. `analizar_almendro.m` no genera resultados biológicos cuando no hay mediciones.

El ajuste final es D = 32.5540351972 − 12.2675969460 × ratio. R² 0.9978542478; MAE 0.137657429 mm; RMSE 0.161696704 mm; máximo residuo 0.271462605 mm; histéresis observada 0.213982589 mm. La sensibilidad es la pendiente del ajuste. La repetibilidad aquí describe dispersión dentro de los resúmenes disponibles, no múltiples campañas independientes ni exactitud micrométrica.

En la ventana térmica seleccionada, la pendiente aparente es 0.119183 µm/°C, R² 0.085809 y recorrido 0.447 µm. Son resultados condicionados a esa selección; no justifican una compensación universal. La compensación térmica permanece desactivada.

Un futuro protocolo en almendro podría observar cuatro horas al día durante dos días sin aporte de riego y tres con riego registrado, documentando hora, dosis, condiciones ambientales y montaje en rama. Ese protocolo no fue ejecutado y no permite atribuir cambios al riego sin controlar las demás variables.
