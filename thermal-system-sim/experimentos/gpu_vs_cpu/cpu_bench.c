/*
 * Experimento: exp(-t) y sin(t) para N valores, en CPU (1 hilo)
 * ----------------------------------------------------------------------
 * Misma cuenta que a3_math.c, pero con N enorme y medida de tiempo.
 * El equivalente en GPU está en gpu_bench.cu (mismos N, dt y checksum).
 *
 * Compilar:  gcc -O2 cpu_bench.c -o cpu_bench -lm
 *            gcc -O3 -march=native cpu_bench.c -o cpu_bench_native -lm
 * Ejecutar:  ./cpu_bench            (N = 10 000 000)
 *            ./cpu_bench 101        (el tamaño de a3_math.c)
 *
 * Mide solo el cálculo (no escribe CSV): fprintf costaría más que exp y sin.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

/* Segundos desde un punto fijo; CLOCK_MONOTONIC no salta si cambia la hora. */
static double ahora(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + 1e-9 * (double)ts.tv_nsec;
}

int main(int argc, char **argv)
{
    const long   n  = (argc > 1) ? atol(argv[1]) : 10000000L;
    const double dt = 1e-6;                 /* t llega hasta n*dt (10 s con el N por defecto) */

    double *y_exp = malloc((size_t)n * sizeof *y_exp);
    double *y_sin = malloc((size_t)n * sizeof *y_sin);
    if (y_exp == NULL || y_sin == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    double t0 = ahora();
    for (long k = 0; k < n; k++) {
        double t = k * dt;                  /* contador entero, como en A3 */
        y_exp[k] = exp(-t);
        y_sin[k] = sin(t);
    }
    double t1 = ahora();

    /* El checksum evita que el compilador elimine el bucle y permite comparar con la GPU. */
    double suma = 0.0;
    for (long k = 0; k < n; k++)
        suma += y_exp[k] + y_sin[k];

    printf("CPU  N = %ld\n", n);
    printf("CPU  tiempo de calculo: %.3f ms\n", (t1 - t0) * 1e3);
    printf("CPU  ns por elemento:   %.2f\n", (t1 - t0) * 1e9 / (double)n);
    printf("CPU  checksum:          %.9e\n", suma);

    free(y_exp);
    free(y_sin);
    return EXIT_SUCCESS;
}
