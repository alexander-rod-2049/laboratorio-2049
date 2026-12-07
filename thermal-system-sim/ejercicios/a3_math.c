/*
 * A3 — math.h
 * ----------------------------------------------------------------------
 * Objetivo:  crear "funciones.csv" con columnas t,exp,sin
 *            para t = 0 .. 10 con paso 0.1  (101 filas de datos)
 *
 * Paso 1 — compila SIN -lm y lee el error del linker:
 *            gcc -Wall -Wextra a3_math.c -o a3
 *          ("undefined reference to `exp'": el compilador sabe que exp
 *           existe, por math.h, pero el linker no encuentra su código,
 *           que vive en la librería libm.)
 * Paso 2 — compila bien:
 *            gcc -Wall -Wextra a3_math.c -o a3 -lm      (o: make a3)
 * Comprobar: python3 plot.py funciones.csv
 *            exp(-t) debe caer de 1 a ~0; sin(t) debe oscilar entre -1 y 1.
 *
 * Aprendes:  header (.h) = declaraciones; librería (-lm) = el código real.
 *            Usar un contador entero para generar t.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>    /* exp, sin, cos, sqrt, fabs, pow, M_PI ... */

int main(void)
{
    const double dt    = 0.1;
    const double t_end = 10.0;
    double t=0.0;

    FILE *data_archivo = fopen("funciones.csv", "w");
    if (data_archivo==NULL){
        perror("fopen");
        return EXIT_FAILURE;
    }
    if (ftell(data_archivo)==0){
        fprintf(data_archivo,"t,exp,sin\n");
    }

    int n = (int) lround((t_end/dt));
     for (int k=0;k<=n;k++){
        t = k * dt;
        fprintf(data_archivo,"%.6lf,%.6lf,%.6lf\n",t,exp(-t),sin(t));
     }

    fclose(data_archivo);
    printf("Listo -> funciones.csv\n");
    return EXIT_SUCCESS;
}
