## Antecedentes

El fraude bancario y las transacciones atípicas representan un riesgo importante para las instituciones financieras porque pueden generar pérdidas económicas, afectar la confianza del cliente y aumentar la exposición regulatoria (Bolton y Hand, 2002). La detección temprana es relevante porque permite identificar eventos sospechosos en etapas iniciales, reducir el impacto financiero y mejorar la respuesta operativa frente a incidentes.

Existen varios enfoques para detectar anomalías en datos financieros. Entre los más comunes se encuentran las reglas basadas en umbrales fijos, que comparan cada valor con límites predefinidos; los métodos estadísticos como la desviación estándar o el Z-score, que evalúan la distancia de un valor respecto a la distribución general; y las técnicas de machine learning, como clustering o Isolation Forest, que pueden identificar patrones complejos en datos históricos (Chandola et al., 2009; Ngai et al., 2011).

Para este caso se eligió el método de desviación estándar (Z-score simplificado) porque es sencillo de implementar, no requiere entrenamiento previo ni grandes volúmenes de datos históricos, y tiene un costo computacional bajo. Además, resulta adecuado para una implementación en C sin librerías externas y funciona como un primer filtro de detección antes de aplicar métodos más complejos.

## Diseño del algoritmo

El método de detección por desviación estándar, también conocido como Z-score simplificado, consiste en calcular la media y la desviación estándar de los montos de todos los movimientos registrados. Con estos valores, se evalúa qué tan lejos se encuentra cada movimiento con respecto al promedio general del conjunto.

Se considera atípico cualquier movimiento cuyo monto se aleje de la media en más de 2 desviaciones estándar, usando el umbral $k = 2$. Este enfoque se basa en la regla empírica y en principios de control estadístico de procesos, y es ampliamente utilizado para identificar valores inusuales o anomalías en datos financieros y de operación.

## Descripción del algoritmo

El algoritmo requiere leer el archivo dos veces: una para calcular las estadísticas del conjunto de montos y otra para clasificar cada movimiento con base en esos valores.

1. Abrir el archivo data-movimientos.txt.
2. Leer todos los registros y extraer el campo "monto" de cada línea.
3. Calcular la media (promedio) de todos los montos.
4. Calcular la desviación estándar de los montos respecto a la media.
5. Definir el umbral superior e inferior como media ± (2 * desviación estándar).
6. Volver a leer el archivo desde el inicio.
7. Para cada registro, comparar su monto contra el umbral.
8. Si el monto está fuera del rango permitido, marcarlo como "movimiento atípico" e imprimir su fecha, hora y monto.
9. Repetir hasta llegar al final del archivo.

## Bibliografía

- Barnett, V. y Lewis, T. Outliers in Statistical Data, 1994.
- Montgomery, D. C. Introduction to Statistical Quality Control, 2020.
- Chandola, V., Banerjee, A. y Kumar, V. Anomaly Detection: A Survey, 2009.
- Bolton, R. J. y Hand, D. J. Statistical fraud detection: A review, 2002.
- Ngai, E. W. T. et al. The application of data mining techniques in financial fraud detection: A classification framework and an academic review, 2011.
