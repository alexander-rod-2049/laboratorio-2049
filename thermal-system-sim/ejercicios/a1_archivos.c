/*
 * A1 — Escribir archivos
 * ----------------------------------------------------------------------
 * Objetivo:  crear "cuadrados.csv" con columnas n,n2,n3 para n = 0..20
 *
 * Compilar:  gcc -Wall -Wextra a1_archivos.c -o a1      (o: make a1)
 * Ejecutar:  ./a1
 * Comprobar: cat cuadrados.csv
 *            python3 plot.py cuadrados.csv
 *
 * Aprendes:  FILE*, fopen, fprintf, fclose, verificar NULL,
 *            especificadores de formato (%d, %f, %.3f)
 *
 * Extra:     cambia el modo "w" por "a", ejecútalo 2 veces y mira el
 *            archivo con cat. ¿Qué pasó? ¿Cuándo querrías usar "a"?
 */

#include <stdio.h>   /* FILE, fopen, fprintf, fclose, perror, printf */
#include <stdlib.h>  /* EXIT_SUCCESS, EXIT_FAILURE */

int main(void)
{
    /* TODO 1: abre el archivo.
     *   Forma general:   FILE *fp = fopen("nombre.csv", "modo");
     *   Modos útiles:    "w" = escribir (borra lo anterior)
     *                    "a" = añadir al final (append)
     *                    "r" = leer
     */
     FILE *fp = fopen("cuadrados.csv", "a");

    /* TODO 2: si fopen falló, fp vale NULL.
     *   Compruébalo, imprime el error con perror("fopen")
     *   y termina con return EXIT_FAILURE;
     *   (¿Por qué fallaría? Prueba luego con una ruta inexistente,
     *    p.ej. "no_existe/cuadrados.csv", y mira el mensaje.)
     */
    if (fp==NULL){
        perror("fopen");
        return EXIT_FAILURE;
    }

    /* TODO 3: escribe la cabecera del CSV: n,n2,n3  (y salto de línea)
     *   fprintf funciona igual que printf, pero su 1er argumento es fp.
     */
    if (ftell(fp)==0){
        fprintf(fp,"n,n2,n3\n");
    }
    /* TODO 4: un bucle for con n de 0 a 20 (inclusive).
     *   En cada vuelta escribe una fila:  n, n al cuadrado, n al cubo.
     *   n es int  -> usa %d
     */

    for (int n=0;n<=20;n++){
        fprintf(fp,"%d,%d,%d\n",n,n*n,n*n*n);
    }

    /* TODO 5: cierra el archivo con fclose.
     *   Pregunta: si olvidas fclose, a veces el archivo queda vacío
     *   o incompleto. Investiga qué es el "buffer" de un FILE*.
     */
    fclose(fp);

    printf("Listo -> cuadrados.csv\n");
    return EXIT_SUCCESS;
}
