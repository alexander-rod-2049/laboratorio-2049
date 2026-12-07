# Exercises: from basic C to a thermal system simulation

These are my warm-up exercises before writing `../termico.c`, a C simulation of a
first-order thermal system:

    C · dT/dt = Q(t) − (T − T_amb) / R        τ = R·C,   T_ss = T_amb + R·Q

The idea is to build every piece I need (file I/O, structs, `math.h`, floating-point
pitfalls, ODEs, numerical integration) in small, testable steps, then assemble them.

## How this was made (AI-tutored, not AI-written)

This is an **AI-guided** learning project, using Claude (Claude Code) as a **tutor**:

- **Claude wrote the scaffolding**: the exercise statements, the template files with
  `TODO`s and their "how to check your result" hints (see `GUIA_EJERCICIOS.md`, in
  Spanish), the `Makefile` and `plot.py`.
- **I wrote the solutions.** Every `TODO` was filled in by me. Claude was explicitly
  instructed *not* to write that code. Instead it reviewed my attempts, pointed out
  bugs, explained compiler messages and asked guiding questions.
- The paper derivations (steady state, time constant, stability bound) were done by me,
  with hints, and checked against the simulation output.

## Progress

```
A. Basic C              B. Dynamic systems           C. Thermal system
A1 files        [x]     B1 ODE + exact solution [x]  C1 paper mapping
A2 structs      [x]     B2 Euler integrator     [x]  C2 free cooling
A3 math.h       [x]     B3 params + input       [x]  C3 heating
A4 float vs int [x]     B4 error and order      [ ]  C4 extensions (ON/OFF, PID)
```

| File | Topic | Result |
|---|---|---|
| `a1_archivos.c` | `fopen` / `fprintf` / `fclose`, `NULL` + `perror` | `cuadrados.csv` |
| `a2_structs.c` | `.` vs `->`, `const`, pass by value vs by pointer | |
| `a3_math.c` | `math.h` and `-lm`, integer loop counter | `a3.png` |
| `a4_flotantes.c` | rounding errors, comparing doubles with a tolerance | |
| `b1_edo_exacta.c` | dx/dt = −x, exact solution, x(τ) = 36.8 % | `b1.png` |
| `b2_euler.c` | explicit Euler, stability vs time step | `b2_*.png` |
| `b3_params_entrada.c` | dx/dt = −a·x + b·u, params in a struct, step input | `b3.png` |
| `b4_error.c` | error and order of the method (pending) | |

## Highlights from my notes

- **Euler stability = a discrete pole.** For dx/dt = −x/τ, Euler gives
  x_{k+1} = (1 − dt/τ)·x_k. It is stable only if |1 − dt/τ| < 1, i.e. **dt < 2τ**.
  Seen in `b2_*.png`: dt = 1.5τ oscillates (a purely numerical artifact, since the real
  system can't oscillate), dt = 2τ oscillates forever, dt = 2.5τ blows up, and dt = τ is
  *deadbeat* (reaches 0 in one step). This is the same as asking whether the pole lies
  inside the unit circle in the z-plane, which leads straight into digital control.
- **"Stable" isn't "accurate".** dt < 2τ only prevents blow-up. For a good match use
  dt ≲ τ/10. With dt = τ/200, B3 is within ~0.15 % of the exact solution, and always
  slightly above it, because 1 − h < e^(−h).
- **Floating point:** `0.1` isn't exact, so use `t = k*dt` (not `t += dt`) and compare
  with a tolerance. Even `floor(0.3/0.1)` is `2`, not `3`.
- **Variable shadowing:** redeclaring `double x` inside a loop silently creates a
  new variable. `-Wall -Wextra` doesn't catch it, but **`-Wshadow`** does. I now compile
  with `gcc -Wall -Wextra -Wshadow`.
- **`x = step(x, dt)` is safe:** the right-hand side is fully evaluated (on a *copy* of
  `x`) before the store. Temporaries only matter for **coupled states**
  (T1 and T2 updated in sequence).
- **`const Params *p`** is a promise by the function not to modify the data. Passing a
  non-const object adds protection, so the conversion is implicit. On an AVR, `const`
  data also needs `PROGMEM` to actually stay in Flash (Harvard architecture).
- **`argc`/`argv`:** the shell splits the words, `execve` hands them to the kernel, and
  libc's `_start` calls `main`. On a bare-metal MCU there's no shell, so it's `int main(void)`.
- **Assembly syntax:** AT&T (`mov src, dst`, the default in gcc/gdb) vs Intel / AVR / ARM
  (`mov dst, src`). Use `gcc -S -masm=intel` to read x86 the "AVR way".
- Small bugs worth remembering: a `;` after `for(...)`, a missing `\n` in `fprintf`
  (the whole CSV ends up on one line, which `wc -l` exposes), and off-by-one loop bounds.

## Build and plot

```bash
gcc -Wall -Wextra -Wshadow b3_params_entrada.c -o b3.out -lm
./b3.out
python3 plot.py b3.csv -o b3.png      # needs matplotlib + pandas (venv in ../.venv)
```

`plot.py`: the first column is time, and each remaining column gets its own subplot.
