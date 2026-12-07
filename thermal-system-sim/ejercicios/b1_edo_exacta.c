/*
 * B1 — ¿Qué es una EDO? ¿Qué es el estado?
 * ----------------------------------------------------------------------
 * Sistema:   dx/dt = -x         con x(0) = x0
 * Solución:  x(t) = x0 * e^(-t)
 *
 * PARTE EN PAPEL (hazla antes de programar):
 *   1. Deriva x(t) = x0*e^(-t). ¿Te da -x(t)? Entonces es solución.
 *   2. ¿Cuánto vale x en t = 1? ¿Qué fracción de x0 es? (~36.8 %)
 *      Esa es la constante de tiempo: aquí tau = 1.
 *   3. ¿Cuánto vale la pendiente dx/dt cuando x = 5? ¿Y cuando x = 1?
 *      Nota: la velocidad de cambio depende SOLO del valor actual de x.
 *      Eso es lo que significa que x sea el "estado".
 *
 * PARTE EN C:
 *   Generar "b1.csv" con columnas t,x  para t = 0..5, dt = 0.05, x0 = 5
 *
 * Compilar:  gcc -Wall -Wextra b1_edo_exacta.c -o b1 -lm   (o: make b1)
 * Comprobar: python3 plot.py b1.csv
 *            en t = 1 -> x ≈ 1.839 ;  en t = 5 -> x ≈ 0.034
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* Solución exacta de dx/dt = -x */
double x_exacta(double t, double x0)
{
    return x0 * exp(-t);
}

int main(void)
{
    const double x0    = 5.0;
    const double dt    = 0.05;
    const double t_end = 5.0;

    FILE * data_edo = fopen("b1.csv", "w");

    if (data_edo == NULL){
        perror("fopen");
        return EXIT_FAILURE;
    }

    fprintf(data_edo,"t,x\n");

    int n = (int) lround (t_end/dt);

   /* Bucle de simulación. */
    for (int k=0;k<=n;k++){
        const double t=k*dt;
        fprintf(data_edo,"%.6f,%.6f\n",t,x_exacta(t,x0));
    }
    fclose(data_edo);

    printf("Listo -> b1.csv\n");
    return EXIT_SUCCESS;
}
