/*
 * B3 — Parámetros en un struct + una entrada externa
 * ----------------------------------------------------------------------
 * Sistema general de primer orden:
 *
 *        dx/dt = -a * x  +  b * u(t)
 *
 *   x  : ESTADO      (lo que evoluciona y recuerdas entre pasos)
 *   u  : ENTRADA     (lo que tú le metes desde fuera; un calefactor, un voltaje...)
 *   a,b: PARÁMETROS  (la "física": constantes del sistema)
 *
 * Entrada: escalón -> u = 0 si t < 1,  u = 1 si t >= 1
 *
 * PARTE EN PAPEL:
 *   1. En estado estable x deja de cambiar: dx/dt = 0.
 *      Con u = 1, despeja x_ss. (Debería darte b/a.)
 *   2. Sin entrada, el sistema es dx/dt = -a*x. Compáralo con B1:
 *      ¿cuánto vale tau en función de a?
 *   3. Con a = 0.5 y b = 2: x_ss = ?   tau = ?
 *
 * Compilar:  gcc -Wall -Wextra b3_params_entrada.c -o b3 -lm  (o: make b3)
 * Graficar:  python3 plot.py b3.csv
 * Comprobar: x arranca en 0, empieza a subir en t = 1, tiende a x_ss,
 *            y en t = 1 + tau ha recorrido ~63 % del camino.
 *
 * ¡Ojo! Este archivo ya tiene la MISMA estructura que termico.c.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double a;
    double b;
} Params;

/* Entrada del sistema en el instante t */
double u(double t)
{
    return (t<1) ? 0.0 :1.0;
}

/* Dinámica: dx/dt dado el estado x, la entrada uk y los parámetros.
 * p es un puntero: se usa p->a, p->b. */
double f(double x, double uk, const Params *p)
{
    return ( - (p->a) * x) + (p->b * uk);
}

/* Un paso de Euler.
 * Necesita t para poder preguntar cuánto vale la entrada. */
double euler_paso(double x, double t, double dt, const Params *p)
{
    double u_buff=u(t);
    
    return x +  dt * f(x, u_buff, p);
}

int main(void)
{
    Params p = { .a = 0.5, .b = 2.0 };

    const double x0    = 0.0;
    const double dt    = 0.01;
    const double t_end = 15.0;

    FILE *archivo_data = fopen("b3.csv", "w");

    if (archivo_data==NULL){
        perror("fopen");
        return EXIT_FAILURE;
    }
    fprintf(archivo_data, "t,x,u\n");

    int muestras = (int) lround(t_end / dt);
    double x = x0;
    
    for (int k = 0; k <= muestras; k++){
        const double t = k * dt;
        fprintf(archivo_data,"%.5lf,%.5lf,%.5lf\n", t, x, u(t));
        x=euler_paso(x, t, dt, &p);
    }

    fclose(archivo_data);
   
    printf("Listo -> b3.csv\n");
    return EXIT_SUCCESS;
}
