/*
 * termico.c — Simulación de un sistema térmico (template)
 *
 * Compilar:  gcc -Wall -Wextra -O2 termico.c -o termico -lm
 * Ejecutar:  ./termico            -> genera salida.csv
 * Graficar:  python3 plot.py salida.csv
 *
 * Modelo sugerido (1er orden, una masa térmica):
 *     C * dT/dt = Q(t) - (T - T_amb) / R
 *   C : capacitancia térmica [J/K]
 *   R : resistencia térmica a ambiente [K/W]
 *   Q : potencia de entrada (calefactor) [W]
 * Luego puedes extenderlo a 2 masas, control ON/OFF, PID, etc.
 */

#include <stdio.h>    /* fopen, fprintf, fclose, perror, printf */
#include <stdlib.h>   /* EXIT_SUCCESS, EXIT_FAILURE */
#include <math.h>     /* exp, sin, fabs... (compila con -lm) */

/* ------------------------------------------------------------------ */
/* 1. Parámetros del sistema                                           */
/* ------------------------------------------------------------------ */
typedef struct {
    double C;       /* capacitancia térmica [J/K] */
    double R;       /* resistencia térmica [K/W]  */
    double T_amb;   /* temperatura ambiente [°C]  */
    /* TODO: agrega lo que necesites (otra masa, ganancias de control...) */
} Params;

/* ------------------------------------------------------------------ */
/* 2. Configuración de la simulación                                   */
/* ------------------------------------------------------------------ */
typedef struct {
    double dt;      /* paso de integración [s] */
    double t_end;   /* tiempo total [s]        */
    double T0;      /* condición inicial [°C]  */
} SimConfig;

/* ------------------------------------------------------------------ */
/* 3. Entrada del sistema: Q(t)                                        */
/* ------------------------------------------------------------------ */
double entrada(double t)
{
    /* TODO: define la potencia de entrada.
     * Ideas: escalón, pulso, rampa, senoidal, o un controlador
     * (en ese caso quizá necesites pasarle también T). */
    // Por ahora no tenemos entrada al sistema.
    (void)t;
    return 0.0;
}

/* ------------------------------------------------------------------ */
/* 4. Dinámica: devuelve dT/dt                                         */
/* ------------------------------------------------------------------ */
double derivada(double T, double Q, const Params *p)
{
    /* TODO: escribe la ecuación diferencial del modelo. */
    R=*p.R;
    C=*p.C;
    T0=*p.T0;
    
    (void)T; (void)Q; (void)p;
    return 0.0;
}

/* ------------------------------------------------------------------ */
/* 5. Integrador: avanza el estado un paso dt                          */
/* ------------------------------------------------------------------ */
double paso_integracion(double T, double t, double dt, const Params *p)
{
    /* TODO: implementa un método numérico.
     * Empieza con Euler explícito; luego prueba RK4 y compara.
     * Pregunta para ti: ¿qué pasa si dt se acerca a R*C? */
    (void)t; (void)dt; (void)p;
    return T;
}

/* ------------------------------------------------------------------ */
/* 6. main: lazo de simulación + escritura a CSV                       */
/* ------------------------------------------------------------------ */
int main(void)
{
    Params p = {
        .C     = 900.0,  // En J/K     /* TODO: valores reales */
        .R     = 1.7,    // En K/W
        .T_amb = 25.0,    // En °C
    };

    SimConfig cfg = {
        .dt    = 1.0,  // En s
        .t_end = 300.0,
        .T0    = 50.0,
    };

    FILE *fp = fopen("salida.csv", "w");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    /* Cabecera CSV: la 1ra columna es el tiempo, el resto se grafica.
     * Si agregas columnas, plot.py las detecta solo. */
    fprintf(fp, "t,T,Q\n");

    double t = 0.0;
    double T = cfg.T0;

    /* TODO: escribe el lazo de simulación.
     *   - calcula la entrada Q en el instante t
     *   - guarda una fila: fprintf(fp, "%.6f,%.6f,%.6f\n", t, T, Q);
     *   - avanza el estado con paso_integracion(...)
     *   - avanza el tiempo
     * Ojo: acumular t += dt mete error de punto flotante;
     *      considera iterar con un contador entero k y t = k*dt. */
    (void)t; (void)T; (void)p;

    fclose(fp);
    printf("Simulación terminada -> salida.csv\n");
    return EXIT_SUCCESS;
}
