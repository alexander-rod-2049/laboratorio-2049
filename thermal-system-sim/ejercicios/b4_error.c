/*
 * B4 — Error y orden de un método numérico
 * ----------------------------------------------------------------------
 * Sistema:   dx/dt = -x,  x(0) = 5,  simulado hasta t = 5
 *
 * Objetivo:  medir el error máximo  max |x_euler - x_exacta|
 *            para varios dt y ver cómo cambia.
 *
 * Salida esperada (forma, no valores exactos):
 *        dt        error_max     cociente
 *     0.100000     0.0XXXXX          -
 *     0.050000     0.0XXXXX        ~2.0
 *     0.025000     0.0XXXXX        ~2.0
 *
 *   cociente = error(dt anterior) / error(dt actual)
 *   ~2  -> al dividir dt entre 2, el error se divide entre 2  -> ORDEN 1
 *   ~16 -> se divide entre 2^4                                -> ORDEN 4 (RK4)
 *
 * Compilar:  gcc -Wall -Wextra b4_error.c -o b4 -lm      (o: make b4)
 *
 * Aprendes:  arreglos, funciones que devuelven un resultado calculado
 *            en un bucle, fabs(), y por qué RK4 es tan popular.
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* TODO: copia f(), euler_paso() y x_exacta() de B2 */

double f(double x)                    { (void)x; return 0.0; }
double euler_paso(double x, double dt){ (void)dt; return x; }
double x_exacta(double t, double x0)  { (void)t; (void)x0; return 0.0; }

/* OPCIONAL — Runge-Kutta de 4º orden.
 * En lugar de 1 pendiente, evalúa 4 y las promedia con pesos:
 *   k1 = f(x)
 *   k2 = f(x + dt/2 * k1)
 *   k3 = f(x + dt/2 * k2)
 *   k4 = f(x + dt   * k3)
 *   x_{k+1} = x + dt/6 * (k1 + 2*k2 + 2*k3 + k4)
 */
double rk4_paso(double x, double dt)
{
    /* TODO (opcional) */
    (void)dt;
    return x;
}

/* Simula de t = 0 a t_end con paso dt y devuelve el error máximo
 * respecto a la solución exacta. NO escribe archivo: solo calcula. */
double error_maximo(double dt, double x0, double t_end)
{
    /* TODO:
     *   double x = x0, err_max = 0.0;
     *   para k = 0..n:
     *       t = k*dt
     *       err = fabs(x - x_exacta(t, x0))
     *       si err > err_max -> actualízalo
     *       x = euler_paso(x, dt)      (luego prueba con rk4_paso)
     *   return err_max;
     */
    (void)dt; (void)x0; (void)t_end;
    return 0.0;
}

int main(void)
{
    const double dts[] = { 0.1, 0.05, 0.025, 0.0125 };
    const int    n_dts = sizeof(dts) / sizeof(dts[0]);   /* nº de elementos */

    printf("%10s %14s %10s\n", "dt", "error_max", "cociente");

    /* TODO: recorre el arreglo dts. Para cada uno:
     *   - calcula error_maximo(dts[i], 5.0, 5.0)
     *   - imprime dt, error y (si i > 0) el cociente con el error anterior
     *   Pista: guarda el error anterior en una variable fuera del bucle.
     */

    (void)n_dts;   /* borra al usarla */
    return 0;
}
