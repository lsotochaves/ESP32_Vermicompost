# Calibración del HW-101 en vermicompost

Se recomienda la calibración gravimétrica. Consiste en medir con el HW-101
varias muestras de vermicompost con distinta humedad. Se usa la misma ESP32
del montaje y se mide a la misma profundidad, con una compactación similar.

Para cada muestra se anota la lectura, se pesa el material y se seca a
70 ± 5 °C hasta que su peso se mantenga constante. Se vuelve a pesar y se
divide el peso perdido entre el peso inicial de la muestra. Al multiplicar
por 100 se obtiene el porcentaje de agua en base húmeda.
[Método de análisis de compost del INIA](https://schcs.cl/wp-content/uploads/2018/11/Analisis-de-compost.pdf#page=30)

Esto se hace con el fin de estimar cuánta agua contiene el vermicompost a
partir de la lectura del sensor. Con esos datos se obtiene una curva de
calibración y se comprueba con otras muestras del lecho.

La prueba en aire y agua de la ficha sirve para comprobar la sonda y obtener
un índice relativo de 0 a 100. Al medir en agua, se respeta la línea de
inmersión y se mantiene seca la electrónica.
