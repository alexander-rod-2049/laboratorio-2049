# Ejercicios: de C básico al sistema térmico

Cada archivo compila tal cual (sin hacer nada todavía) y tiene sus `TODO`.
Al principio de cada uno está: el objetivo, cómo compilar y **cómo saber si te salió bien**.

```
A. C básico            B. Sistemas dinámicos       C. Sistema térmico
A1 archivos ─┐         B1 EDO y solución exacta    C1 mapeo en papel
A2 structs   ├──────►  B2 integrador de Euler  ──► C2 enfriamiento
A3 math.h  ──┘         B3 parámetros + entrada     C3 calentamiento
A4 float vs int        B4 error y orden            C4 extensiones
```

## Bloque A — C básico

| Archivo | Tema | Comprobación |
|---|---|---|
| `a1_archivos.c` | `fopen`, `fprintf`, `fclose`, `NULL` | `cuadrados.csv` grafica n² y n³ |
| `a2_structs.c` | `.` vs `->`, `const`, `&`, por valor vs por puntero | `escalar_mal` no cambia nada (y sabes por qué) |
| `a3_math.c` | `math.h` y `-lm`, contador entero | `exp(-t)` cae, `sin(t)` oscila |
| `a4_flotantes.c` | errores de redondeo | `0.1*10 != 1.0` exacto; `t += dt` se desvía |

## Bloque B — Sistemas dinámicos

| Archivo | Tema | Comprobación |
|---|---|---|
| `b1_edo_exacta.c` | EDO, estado, solución exacta | x(1) ≈ 1.839 |
| `b2_euler.c` | Euler explícito, estabilidad | `./b2 0.1` ≈ exacta; `./b2 2.5` explota |
| `b3_params_entrada.c` | estado / entrada / parámetros | x → b/a = 4, tau = 2 |
| `b4_error.c` | orden del método, RK4 opcional | cociente ≈ 2 (Euler), ≈ 16 (RK4) |

## Bloque C — Sistema térmico (en `../termico.c`)

**C1. Mapeo en papel (sin código).** Escribe

    C · dT/dt = Q − (T − T_amb) / R

con la forma de B3: `dx/dt = −a·x + b·u`.
- ¿Qué hace de `a`? ¿Y de `b`? ¿Y de `u`?
- T_amb estorba: define `x = T − T_amb` (ΔT). ¿Cómo queda la ecuación?
- Con eso: `tau = ?` y `T_ss = ?`, en función de R, C, Q y T_amb.

**C2. Enfriamiento libre.** Q = 0, T0 = 50 °C, C = 900, R = 1.7, t_end ≈ 7500 s.
Comprobación: en t = tau ≈ 1530 s → T ≈ 34.2 °C.

**C3. Calentamiento.** T0 = 25 °C, Q = 20 W (escalón).
Comprobación: T → T_amb + R·Q ≈ 59 °C, y en t = tau va por ~46.5 °C.

**C4. Extensiones.** Control ON/OFF con histéresis → dos masas (el estado pasa a ser un arreglo) → PID.

## Graficar

```bash
python3 plot.py archivo.csv              # ventana
python3 plot.py archivo.csv -o fig.png   # guarda imagen
```
Primera columna = tiempo (eje x); cada columna restante = una subgráfica.
Requiere: `pip install matplotlib pandas`

## Compilar

```bash
gcc -Wall -Wextra a1_archivos.c -o a1        # a mano (recomendado al inicio)
make a1                                      # con el Makefile
make                                         # todo
make clean                                   # borra binarios y CSV
```

Leer los errores del compilador **de arriba hacia abajo**: el primero suele causar los demás.
