/*
 * A4 — Los double no son exactos
 * ----------------------------------------------------------------------
 * Objetivo:  ver con tus ojos por qué en una simulación conviene
 *            t = k * dt   en lugar de   t += dt
 *
 * Compilar:  gcc -Wall -Wextra a4_flotantes.c -o a4      (o: make a4)
 *
 * Aprendes:  0.1 no tiene representación exacta en binario
 *            (igual que 1/3 no la tiene en decimal: 0.3333...).
 *            Cada suma redondea un poquito, y los errores se acumulan.
 */

#include <stdio.h>

int main(void)
{
    /* ---------- Parte 1: 0.1 sumado 10 veces ---------- */

    double suma = 0.0;

    for (int i=0; i<10;i++){
        suma+=0.1;
    }

    printf ("Suma: %.17f ; %.17f\n", suma, 10*0.1);
    if (suma==1.0){
        printf("Son iguales\n");
    }
    else {
        printf ("No son iguales\n");
    }
    /* ---------- Parte 2: en una simulación real ---------- */

    const double dt = 0.1;
    const int    N  = 75000;     /* como 7500 s con dt = 0.1 */
    double t = 0.0;
    double t_exacto =0.0;
    for (int i=0; i<N;i++){
        t += dt;
    }
    t_exacto =  N * dt;
    printf("t por sumas: %.12f\nt_exacto: %.12f\n", t, t_exacto);
    printf("Diferencia: %.12f\n", t_exacto-t);
    
    /* Pregunta para pensar: en el sistema térmico, si quieres
     * encender el calefactor justo en t == 100.0, ¿qué podría salir
     * mal con t += dt? ¿Cómo lo escribirías de forma segura? */
    /* Que no sea 100.0 exactamente por lo que no se llegaría a encender
    el calefactor. Podría poner (en pseudocode)-> t >= 100-tol and t<=100+tol
    donde tol=0.01; O el fabs(t-100.0)<tol como dijiste */ 
    return 0;
}
