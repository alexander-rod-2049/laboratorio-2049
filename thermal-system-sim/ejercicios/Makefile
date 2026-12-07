# Uso:
#   make a1         compila solo a1_archivos.c  -> ./a1
#   make            compila todo
#   make clean      borra binarios y CSV
#
# Recomendación: los primeros ejercicios compílalos A MANO con gcc
# para acostumbrarte; usa make cuando ya te aburra escribirlo.

CC     = gcc
CFLAGS = -Wall -Wextra -O0 -g
LDLIBS = -lm

PROGS = a1 a2 a3 a4 b1 b2 b3 b4

all: $(PROGS)

a1: a1_archivos.c
a2: a2_structs.c
a3: a3_math.c
a4: a4_flotantes.c
b1: b1_edo_exacta.c
b2: b2_euler.c
b3: b3_params_entrada.c
b4: b4_error.c

$(PROGS):
	$(CC) $(CFLAGS) $< -o $@ $(LDLIBS)

clean:
	rm -f $(PROGS) *.csv *.png

.PHONY: all clean
