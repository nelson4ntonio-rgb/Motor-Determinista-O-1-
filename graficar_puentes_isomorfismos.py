import os
import sys
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

CSV_FILE = "isomorfismo_binario_luct.csv"
if not os.path.exists(CSV_FILE):
    print(f"[ERROR]: '{CSV_FILE}' no encontrado. Ejecute primero ./audit_zero_carry.", file=sys.stderr)
    sys.exit(1)

df = pd.read_csv(CSV_FILE)

# Datos exactos de la expansión decimal de 1/49 en bloques de 2 dígitos
k_terms = np.arange(1, 11)
potencias_puras = 2 ** k_terms
digitos_1_49 = np.array([2, 4, 8, 16, 32, 65, 30, 61, 22, 44])

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(13.8, 5.2), dpi=150)

# Panel 1: Serie de Duplicación en 1/49 (Nivel 1) vs Ruptura Elástica (Nivel 3)
ax1.plot(k_terms, potencias_puras, "o--", color="#1f77b4", linewidth=2.0, markersize=5.5,
         label=r"Potencias Puras $2^k$ (Sin Límite)")
ax1.plot(k_terms, digitos_1_49, "s-", color="#d9534f", linewidth=2.2, markersize=5.5,
         label=r"Dígitos Decimales en $1/49$")
ax1.axvline(6, color="#222222", linestyle=":", linewidth=1.4, label=r"Umbral de Acarreo ($k=6 \to 65$)")
ax1.text(
    6.25,
    6.5,
    "Ruptura Elástica (Nivel 3):\n$k=6$: $64 + 1 = 65$\nAcarreo acumulado",
    fontsize=8.8,
    bbox=dict(boxstyle="round,pad=0.4", facecolor="#f8f9fa", edgecolor="#cccccc"),
)
ax1.set_yscale("log")
ax1.set_xlabel("Índice de Término ($k$)", fontsize=10.5, fontweight="bold")
ax1.set_ylabel("Magnitud (Escala Logarítmica)", fontsize=10.5, fontweight="bold")
ax1.set_title(r"Serie de Duplicación en $1/49 = \sum 2^k / 100^k$ (Nivel 1)", fontsize=11.5, fontweight="bold")
ax1.grid(True, linestyle=":", alpha=0.55)
ax1.legend(loc="upper left", fontsize=8.8)

# Panel 2: Verificación Algorítmica Zero-Carry en C99
y_pos = np.arange(len(df))
estados = df["zero_carry"].values
colores = ["#2ca02c" if e == 1 else "#d9534f" for e in estados]

ax2.barh(y_pos, estados, color=colores, edgecolor="#222222", height=0.58)
ax2.set_yticks(y_pos)
ax2.set_yticklabels(df["cruce"].values, fontsize=9.2, fontweight="bold")
ax2.set_xlim(-0.2, 1.3)
ax2.set_xlabel("Estado de Verificación Zero-Carry (1 = Conforme, 0 = Falla)", fontsize=10.5, fontweight="bold")
ax2.set_title("Verificación Algorítmica Zero-Carry en C99", fontsize=11.5, fontweight="bold")
ax2.grid(axis="x", linestyle=":", alpha=0.55)

for i, e in enumerate(estados):
    if e == 1:
        ax2.text(0.05, i, "ZERO-CARRY OK (Sin Acarreo)", va="center", ha="left",
                 fontsize=8.8, fontweight="bold", color="#ffffff")
    else:
        ax2.text(0.05, i, "ACARREO DETECTADO (Falla Esperada)", va="center", ha="left",
                 fontsize=8.8, fontweight="bold", color="#111111")

ax2.text(0.5, -0.82, "Condición Formal: Convolución de bits sin coeficientes >= 2",
         ha="center", va="center", fontsize=8.8, style="italic")

plt.tight_layout()
plt.savefig("comparativa_puentes_isomorfismos.png", dpi=150)
print("[OK] Gráfico 'comparativa_puentes_isomorfismos.png' generado a partir de 'isomorfismo_binario_luct.csv'.")
