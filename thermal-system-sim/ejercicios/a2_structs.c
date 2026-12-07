/*
 * A2 — Structs y punteros a struct
 * ----------------------------------------------------------------------
 * Objetivo:  entender  .  vs  ->  , const, y por valor vs por puntero
 *
 * Compilar:  gcc -Wall -Wextra a2_structs.c -o a2      (o: make a2)
 *
 * Salida esperada cuando termines:
 *   Inicial:          2.00 x 3.00, area = 6.00
 *   Tras escalar:     4.00 x 6.00, area = 24.00
 *   Tras escalar_mal: 4.00 x 6.00, area = 24.00   <- ¡no cambió!
 *
 * Chuleta:
 *   Rect r;        r.ancho      -> r ES el struct, se usa punto
 *   Rect *pr;      pr->ancho    -> pr es la DIRECCIÓN del struct, se usa flecha
 *                  (*pr).ancho  -> idéntico a pr->ancho
 *   &r             -> "la dirección de r" (convierte Rect en Rect*)
 */

#include <stdio.h>

typedef struct {
    double ancho;
    double alto;
} Rect;

/* No cambiará el valor al que se apunta, se "promete". */
double area(const Rect *r)
{
    return r->alto * r->ancho;
}

/* MODIFICA el rectángulo original (recibe su dirección). */
void escalar(Rect *r, double k)
{
    /* TODO: multiplica ancho y alto por k, accediendo con -> */
    r->alto*=k;
    r->ancho*=k;
}

/* Recibe una COPIA del rectángulo (por valor). */
void escalar_mal(Rect r, double k)
{

    r.ancho*=k;
    r.alto*=k;
    printf("Los valores del rectángulo copiado son -> Alto: %f ; Ancho: %f.\n",r.alto,r.ancho);
}

/* Ya está hecha: úsala para imprimir. */
void imprimir(const char *etiqueta, const Rect *r)
{
    printf("%-18s %.2f x %.2f, area = %.2f\n",
           etiqueta, r->ancho, r->alto, area(r));
}

int main(void)
{
    Rect r = { .ancho = 2.0, .alto = 3.0 };
    imprimir("Inicial:", &r);

    /* TODO 1: llama a escalar() con factor 2 e imprime "Tras escalar:".
     *         Ojo: escalar pide un Rect*, y r es un Rect. ¿Qué operador
     *         te da la dirección de r? */
    escalar(&r,2);
    imprimir("Tras escalar:",&r);

    /* TODO 2: llama a escalar_mal() con factor 10 e imprime
     *         "Tras escalar_mal:". ¿Cambió r? Explícate por qué con
     *         tus propias palabras en un comentario aquí abajo. */

     escalar_mal(r,10);
     imprimir("Tras escalar_mal:",&r);
    // Entendería que cuando se pasa a la función, se hace una copia, pero no sé por qué, debe ser como está hecho el lenguaje.

    /* TODO 3 (extra): dentro de area(), intenta hacer r->ancho = 0;
     *         compila y lee el error. Eso es el const trabajando.
     *         Luego bórralo. */

    /* a2_structs.c: In function ‘area’:
        a2_structs.c:30:14: error: assignment of member ‘ancho’ in read-only object
        30 |     r->ancho = 0;
           |              ^      */
    return 0;
}
