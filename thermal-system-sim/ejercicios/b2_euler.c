/*
 * B2 — Tu primer integrador: Euler explícito
 * ----------------------------------------------------------------------
 * Sistema:   dx/dt = f(x) = -x     con x(0) = 5     (tau = 1)
 *
 * Idea de Euler:
 *   Si sé dónde estoy (x_k) y hacia dónde voy (pendiente f(x_k)),
 *   doy un pasito de duración dt en esa dirección:
 *
 *        x_{k+1} = x_k + dt * f(x_k)
 *
 *   Es una recta tangente: funciona bien si dt es pequeño respecto a tau.
 *
 * Compilar:  gcc -Wall -Wextra b2_euler.c -o b2 -lm      (o: make b2)
 * Ejecutar:  ./b2 0.1          <- el paso dt se pasa por línea de comandos
 * Graficar:  python3 plot.py b2.csv
 *
 * Experimento (corre y grafica cada uno):
 *   ./b2 0.1   -> euler ≈ exacta
 *   ./b2 0.5   -> se separa un poco
 *   ./b2 1.5   -> ¿oscila?
 *   ./b2 2.5   -> ¿explota?
 *   Compara con la regla de estabilidad de Euler: dt < 2*tau
 *   (Reto en papel: con f(x) = -x, escribe x_{k+1} en función de x_k.
 *    Te queda x_{k+1} = (algo) * x_k. ¿Para qué dt ese "algo" tiene
 *    valor absoluto < 1? Ahí está la demostración de la regla.)
 */

#include <stdio.h>
#include <stdlib.h>   /* atof */
#include <math.h>

/* Dinámica: devuelve dx/dt dado el estado actual */
double f(double x)
{
    
    return -x;
}

/* Un paso de Euler: devuelve el estado en t + dt */
double euler_paso(double x, double dt)
{
    double x_next = x + dt * f(x);
    
    return x_next;
}

/* Solución exacta (cópiala de B1) */
double x_exacta(double t, double x0)
{
    double x = x0 * exp(-t);
    return x;
}

int main(int argc, char *argv[])
{
    /* Lee dt desde la línea de comandos (ya está hecho). */
    double dt = 0.1;
    if (argc > 1) {
        dt = atof(argv[1]);
    }
    if (dt <= 0.0) {
        fprintf(stderr, "dt debe ser > 0\n");
        return EXIT_FAILURE;
    }

    const double x0    = 5.0;
    const double t_end = 10.0;

    FILE *archivo_data = fopen("b2.csv", "w");
    if (archivo_data==NULL){
        perror("fopen");
        return EXIT_FAILURE;
    }

    fprintf(archivo_data, "t,x_euler,x_exacta\n");

    double x = x0;
    int muestras = (int) lround(t_end / dt);
    
    for (int k = 0; k<=muestras;k++){
        const double t=dt*k;
        double x_exacto = x_exacta(t,x0);
        fprintf(archivo_data,"%.5lf,%.5lf,%.5lf\n",t,x,x_exacto);
        x = euler_paso(x,dt);
    }
    printf("Listo -> b2.csv  (dt = %g)\n", dt);
    fclose(archivo_data);
    return EXIT_SUCCESS;
}
