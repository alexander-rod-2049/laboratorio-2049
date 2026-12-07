#!/usr/bin/env python3
"""
plot.py — Grafica un CSV generado por la simulación.

Uso:
    python3 plot.py salida.csv            # muestra la ventana
    python3 plot.py salida.csv -o fig.png # guarda imagen

Asume: 1ra columna = tiempo, resto = señales (una subgráfica por columna).
Requiere: pip install matplotlib pandas
"""
import argparse
import sys

import matplotlib.pyplot as plt
import pandas as pd


def main():
    ap = argparse.ArgumentParser(description="Graficar salida de simulación")
    ap.add_argument("csv", help="archivo CSV (t,señal1,señal2,...)")
    ap.add_argument("-o", "--output", help="guardar figura (png/pdf/svg)")
    args = ap.parse_args()

    try:
        df = pd.read_csv(args.csv)
    except Exception as e:
        sys.exit(f"No se pudo leer {args.csv}: {e}")

    if df.shape[1] < 2 or df.empty:
        sys.exit("El CSV necesita al menos 2 columnas y 1 fila de datos.")

    tcol = df.columns[0]
    signals = df.columns[1:]

    fig, axes = plt.subplots(len(signals), 1, sharex=True,
                             figsize=(9, 2.6 * len(signals)), squeeze=False)

    for ax, col in zip(axes[:, 0], signals):
        ax.plot(df[tcol], df[col], linewidth=1.6)
        ax.set_ylabel(col)
        ax.grid(True, alpha=0.3)
        ax.spines[["top", "right"]].set_visible(False)

    axes[-1, 0].set_xlabel(f"{tcol} [s]")
    fig.suptitle(f"Simulación — {args.csv}")
    fig.tight_layout()

    if args.output:
        fig.savefig(args.output, dpi=150)
        print(f"Figura guardada en {args.output}")
    else:
        plt.show()


if __name__ == "__main__":
    main()
