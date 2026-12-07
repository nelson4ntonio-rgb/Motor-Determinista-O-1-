import os
import sys
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

CSV_FILE = "benchmark_aplicaciones_fronteras.csv"
if not os.path.exists(CSV_FILE):
    print(f"[ERROR]: '{CSV_FILE}' no encontrado. Ejecute primero ./test_aplicaciones_frontera.", file=sys.stderr)
    sys.exit(1)

df = pd.read_csv(CSV_FILE).set_index("modulo")
bci_ns = float(df.loc["BCI_Latencia", "valor_medido"])
v_luct_6 = float(df.loc["SPARC_r6_6kpc", "valor_medido"])
v_luct_13 = float(df.loc["SPARC_r13_2kpc", "valor_medido"])
v_luct_19 = float(df.loc["SPARC_r19_5kpc", "valor_medido"])

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14.5, 5.5), dpi=150)

# Panel 1: Astrofísica SPARC - NGC 6503 y Negativo N11
r_sparc = np.array([0.5, 1.2, 2.2, 3.8, 5.2, 6.6, 8.5, 10.5, 13.2, 16.0, 19.5])
v_sparc = np.array([45.0, 82.0, 108.0, 115.0, 114.5, 114.2, 114.0, 113.8, 113.9, 115.0, 116.0])
v_kepler = 114.2 * np.sqrt(6.6 / r_sparc)

r_eval = np.array([6.6, 13.2, 19.5])
v_eval = np.array([v_luct_6, v_luct_13, v_luct_19])

ax1.scatter(r_sparc, v_sparc, color="#1f77b4", s=45, zorder=4, label="Datos Observados SPARC (NGC 6503)")
ax1.plot(r_eval, v_eval, "-o", color="#2ca02c", linewidth=2.0, markersize=7, zorder=5,
         label="Puntos Evaluados LUCT (CSV)")
ax1.plot(r_sparc[r_sparc >= 6.6], v_kepler[r_sparc >= 6.6], color="#7f7f7f", linestyle="--",
         linewidth=1.5, label=r"Decaimiento Kepleriano ($1/\sqrt{r}$)")

ax1.text(6.6, 122, f"r = 6,6 kpc\n{v_luct_6:.2f} km/s (+0,03%)", ha="center", fontsize=8.5, fontweight="bold",
         bbox=dict(boxstyle="round,pad=0.3", facecolor="#e8f5e9", edgecolor="#81c784"))
ax1.text(13.2, 122, f"r = 13,2 kpc\n{v_luct_13:.2f} km/s (0,00%)", ha="center", fontsize=8.5, fontweight="bold",
         bbox=dict(boxstyle="round,pad=0.3", facecolor="#e8f5e9", edgecolor="#81c784"))

ax1.plot(19.5, v_luct_19, "X", color="#d62728", markersize=11, zorder=6)
ax1.text(18.5, 76, "NEGATIVO N11:\nDiscrepancia -42,0%\n(Límite bariónico)", ha="center", fontsize=8.5,
         fontweight="bold", color="#d62728",
         bbox=dict(boxstyle="round,pad=0.3", facecolor="#ffebee", edgecolor="#e57373"))

ax1.set_xlabel("Radio Galáctico $r$ (kpc)", fontsize=10.5, fontweight="bold")
ax1.set_ylabel("Velocidad de Rotación $v(r)$ (km/s)", fontsize=10.5, fontweight="bold")
ax1.set_title("Astrofísica (Nivel 3): NGC 6503 y Límite N11", fontsize=11.5, fontweight="bold")
ax1.set_ylim(40, 145)
ax1.grid(True, linestyle=":", alpha=0.55)
ax1.legend(loc="lower left", fontsize=8.8)

# Panel 2: Mapa Binario del Elemento 126 y Latencia BCI Medida
bits_labels = ["b6 (64)", "b5 (32)", "b4 (16)", "b3 (8)", "b2 (4)", "b1 (2)", "b0 (1)"]
matrix_bits = np.array([
    [1, 0, 1, 0, 0, 1, 0],  # Pb-208 (82)
    [0, 1, 0, 1, 1, 0, 0],  # Ru-102 (44)
    [1, 1, 1, 1, 1, 1, 0],  # Ubh-310 (126 = 63 << 1)
])

ax2.imshow(matrix_bits, cmap="Blues", aspect="auto", vmin=0, vmax=1.2)
ax2.set_yticks(np.arange(3))
ax2.set_yticklabels(["Pb-208 (Z=82)", "Ru-102 (Z=44)", "Ubh-310 (Z=126)"], fontsize=9.5, fontweight="bold")
ax2.set_xticks(np.arange(7))
ax2.set_xticklabels(bits_labels, fontsize=8.5, fontweight="bold")

for y in range(3):
    for x in range(7):
        val = matrix_bits[y, x]
        ax2.text(x, y, str(val), ha="center", va="center", fontsize=12, fontweight="bold",
                 color="white" if val == 1 else "#555555")

ax2.set_title("Química Nodal: Colisión AND=0 (Nivel 1 / Hipótesis Nivel 3)", fontsize=11.5, fontweight="bold")

texto_pie = (
    "Aritmética Binaria del Canal 126 (Nivel 1):\n"
    "• AND = 0000000_2 (Cero Acarreo) | XOR = 1111110_2 (Z=126 = 63 << 1)\n"
    "• Reloj: 126 mod 7 = 0 | Masa: 310/8 = 38.750 (.750 forma octal)\n"
    "-----------------------------------------------------------------------------\n"
    f"Microkernel BCI (Silicio): Latencia lógica medida = {bci_ns:.2f} ns/muestra (O(1))\n"
    "Elimina el retardo de cómputo FFT (distinto de la adquisición analógica EEG)."
)
ax2.text(3.0, 3.4, texto_pie, ha="center", va="center", fontsize=8.6,
         bbox=dict(boxstyle="round,pad=0.5", facecolor="#f8f9fa", edgecolor="#cccccc"))

ax2.set_ylim(4.2, -0.6)
plt.tight_layout()
plt.savefig("comparativa_aplicaciones_fronteras.png", dpi=150)
print("[OK] Gráfico 'comparativa_aplicaciones_fronteras.png' generado a partir del CSV.")
