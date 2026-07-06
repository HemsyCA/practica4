#include <stdio.h>

static double raiz_cuadrada(double x) {
    double g = x;
    int i;
    if (x < 0) return 0;
    for (i = 0; i < 20; i++) g = (g + x / g) / 2.0;
    return g;
}

int main(void) {
    FILE *f;
    char fecha[20], hora[10], tipo[30];
    float montos[100], monto, media, varianza, desviacion, lim_inf, lim_sup;
    int n = 0, i;

    // Lectura del archivo para obtener los montos
    f = fopen("data-movimientos.txt", "r");
    if (f == NULL) {
        printf("No se pudo abrir el archivo.\n");
        return 1;
    }
    while (fscanf(f, "%[^,],%[^,],%[^,],%f", fecha, hora, tipo, &monto) == 4) {
        montos[n++] = monto;
    }
    fclose(f);

    // Cálculo de la media
    media = 0;
    for (i = 0; i < n; i++) media += montos[i];
    media /= n;

    // Cálculo de la desviación estándar
    varianza = 0;
    for (i = 0; i < n; i++) {
        float d = montos[i] - media;
        varianza += d * d;
    }
    varianza /= n;
    desviacion = (float)raiz_cuadrada(varianza);
    lim_inf = media - 2 * desviacion;
    lim_sup = media + 2 * desviacion;

    // Detección de movimientos atípicos
    f = fopen("data-movimientos.txt", "r");
    while (fscanf(f, "%[^,],%[^,],%[^,],%f", fecha, hora, tipo, &monto) == 4) {
        if (monto < lim_inf || monto > lim_sup) {
            printf("%s,%s,%s,%.2f -> movimiento atípico\n", fecha, hora, tipo, monto);
        }
    }
    fclose(f);

    return 0;
}
