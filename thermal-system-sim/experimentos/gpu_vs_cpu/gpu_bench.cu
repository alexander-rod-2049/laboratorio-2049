/*
 * Experimento: exp(-t) y sin(t) para N valores, en GPU (CUDA)
 * ----------------------------------------------------------------------
 * Misma cuenta que cpu_bench.c, con un hilo de GPU por elemento.
 *
 * Compilar:  nvcc -O2 -arch=native gpu_bench.cu -o gpu_bench
 * Ejecutar:  ./gpu_bench            (N = 10 000 000)
 *            ./gpu_bench 101        (el tamaño de a3_math.c)
 *
 * Qué se mide por separado (cudaEvent mide con el reloj de la GPU):
 *   - arranque: la primera llamada a CUDA crea el contexto (cientos de ms)
 *   - kernel:   el cálculo
 *   - copia:    traer los resultados de la GPU a la RAM (cruza el bus PCIe)
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Cualquier llamada CUDA devuelve un código de error: hay que revisarlo,
 * igual que revisas el NULL de fopen. */
#define CUDA_CHECK(llamada)                                                   \
    do {                                                                      \
        cudaError_t e = (llamada);                                            \
        if (e != cudaSuccess) {                                               \
            fprintf(stderr, "CUDA error en %s:%d: %s\n",                      \
                    __FILE__, __LINE__, cudaGetErrorString(e));               \
            exit(EXIT_FAILURE);                                               \
        }                                                                     \
    } while (0)

/* __global__ = se llama desde la CPU y se ejecuta en la GPU.
 * Cada hilo calcula UN elemento: su índice global es k. */
__global__ void calcular(double *y_exp, double *y_sin, long n, double dt)
{
    long k = (long)blockIdx.x * blockDim.x + threadIdx.x;
    if (k < n) {                    /* el último bloque puede sobrar hilos */
        double t = k * dt;
        y_exp[k] = exp(-t);
        y_sin[k] = sin(t);
    }
}

static double ahora(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + 1e-9 * (double)ts.tv_nsec;
}

int main(int argc, char **argv)
{
    const long   n  = (argc > 1) ? atol(argv[1]) : 10000000L;
    const double dt = 1e-6;

    /* Arranque de CUDA (contexto). cudaFree(0) fuerza la inicialización. */
    double ta = ahora();
    CUDA_CHECK(cudaFree(0));
    double tb = ahora();

    cudaDeviceProp prop;
    CUDA_CHECK(cudaGetDeviceProperties(&prop, 0));
    printf("GPU  %s (%d SMs, compute %d.%d)\n",
           prop.name, prop.multiProcessorCount, prop.major, prop.minor);
    printf("GPU  N = %ld\n", n);
    printf("GPU  arranque de CUDA:  %.1f ms\n", (tb - ta) * 1e3);

    size_t bytes = (size_t)n * sizeof(double);
    double *d_exp, *d_sin;                      /* d_ = memoria en el "device" */
    CUDA_CHECK(cudaMalloc(&d_exp, bytes));
    CUDA_CHECK(cudaMalloc(&d_sin, bytes));

    const int hilos_por_bloque = 256;
    const long bloques = (n + hilos_por_bloque - 1) / hilos_por_bloque;  /* división hacia arriba */

    cudaEvent_t ini, fin;
    CUDA_CHECK(cudaEventCreate(&ini));
    CUDA_CHECK(cudaEventCreate(&fin));

    /* Lanzamiento de calentamiento (carga el kernel en la GPU); no se mide. */
    calcular<<<bloques, hilos_por_bloque>>>(d_exp, d_sin, n, dt);
    CUDA_CHECK(cudaGetLastError());
    CUDA_CHECK(cudaDeviceSynchronize());

    /* Lanzamiento medido. */
    CUDA_CHECK(cudaEventRecord(ini));
    calcular<<<bloques, hilos_por_bloque>>>(d_exp, d_sin, n, dt);
    CUDA_CHECK(cudaEventRecord(fin));
    CUDA_CHECK(cudaEventSynchronize(fin));
    CUDA_CHECK(cudaGetLastError());
    float ms_kernel = 0.0f;
    CUDA_CHECK(cudaEventElapsedTime(&ms_kernel, ini, fin));

    /* Copia de vuelta a la RAM. */
    double *y_exp = (double *)malloc(bytes);
    double *y_sin = (double *)malloc(bytes);
    if (y_exp == NULL || y_sin == NULL) {
        perror("malloc");
        return EXIT_FAILURE;
    }
    double tc = ahora();
    CUDA_CHECK(cudaMemcpy(y_exp, d_exp, bytes, cudaMemcpyDeviceToHost));
    CUDA_CHECK(cudaMemcpy(y_sin, d_sin, bytes, cudaMemcpyDeviceToHost));
    double td = ahora();

    double suma = 0.0;
    for (long k = 0; k < n; k++)
        suma += y_exp[k] + y_sin[k];

    printf("GPU  tiempo de kernel:  %.3f ms\n", ms_kernel);
    printf("GPU  copia GPU->RAM:    %.3f ms\n", (td - tc) * 1e3);
    printf("GPU  kernel + copia:    %.3f ms\n", ms_kernel + (td - tc) * 1e3);
    printf("GPU  checksum:          %.9e\n", suma);

    free(y_exp);
    free(y_sin);
    CUDA_CHECK(cudaFree(d_exp));
    CUDA_CHECK(cudaFree(d_sin));
    CUDA_CHECK(cudaEventDestroy(ini));
    CUDA_CHECK(cudaEventDestroy(fin));
    return EXIT_SUCCESS;
}
