import os
import sys
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

CSV_FILE = "curvas_einstein_lut.csv"
if not os.path.exists(CSV_FILE):
    print(f"[ERROR]: '{CSV_FILE}' no encontrado. Ejecute primero './luct_einstein_lut'.", file=sys.stderr)
    sys.exit(1)

df = pd.read_csv(CSV_FILE)
df_cor = df[df["material"] == "Corindon"]
df_gra = df[df["material"] == "Grafito"]

T_cor, Cp_cor, Cv_cor_1u = df_cor["T"].values, df_cor["Cp_exp"].values, df_cor["Cv_calc_1u"].values
T_gra, Cp_gra, Cv_gra_1u, Cv_gra_2u = (
    df_gra["T"].values, df_gra["Cp_exp"].values,
    df_gra["Cv_calc_1u"].values, df_gra["Cv_calc_2u"].values
)

rms_cor = np.sqrt(np.mean(((Cv_cor_1u - Cp_cor) / Cp_cor) ** 2)) * 100.0
rms_gra_1u = np.sqrt(np.mean(((Cv_gra_1u - Cp_gra) / Cp_gra) ** 2)) * 100.0
rms_gra_2u = np.sqrt(np.mean(((Cv_gra_2u - Cp_gra) / Cp_gra) ** 2)) * 100.0
TRES_R = 3.0 * 8.314462618

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 5.5), dpi=150)

# Panel 1: Corindón (17 puntos)
ax1.scatter(T_cor, Cp_cor, color="#1f77b4", s=45, zorder=3, label=f"NIST SRM 720 ({len(T_cor)} pts medidos)")
ax1.plot(T_cor, Cv_cor_1u, "-o", color="#2ca02c", markersize=3.5, linewidth=2.2,
         label=rf"LUCT Einstein LUT ($\theta=710$ K, RMS: {rms_cor:.2f}%)")
ax1.axhline(TRES_R, color="#d62728", linestyle="--", linewidth=1.4, label="Límite Dulong-Petit (3R = 24.94)")
ax1.set_title(r"Capacidad Calorífica Corindón ($\mathrm{Al_2O_3}$)", fontsize=12, fontweight="bold")
ax1.set_xlabel("Temperatura T (K)", fontsize=11, fontweight="bold")
ax1.set_ylabel(r"$C_v$ [J/(mol-átomo$\cdot$K)]", fontsize=11, fontweight="bold")
ax1.set_ylim(12, 28)
ax1.grid(True, linestyle=":", alpha=0.6)
ax1.legend(loc="lower right", fontsize=9)

# Panel 2: Grafito (15 puntos)
ax2.scatter(T_gra, Cp_gra, color="#222222", s=40, zorder=3, label=f"NIST-JANAF ({len(T_gra)} pts medidos)")
ax2.plot(T_gra, Cv_gra_2u, "-o", color="#2ca02c", markersize=3.5, linewidth=2.2,
         label=rf"LUCT 2 Umbrales Anisótropos (RMS: {rms_gra_2u:.2f}%)")
ax2.plot(T_gra, Cv_gra_1u, ":s", color="#d62728", markersize=3.5, linewidth=1.8,
         label=rf"1 Umbral Isótropo ($\theta=1081$ K, RMS: {rms_gra_1u:.2f}% - Falla)")
ax2.axhline(TRES_R, color="#d62728", linestyle="--", linewidth=1.2, alpha=0.7)
ax2.set_title("Grafito: Anisotropía Reticular (15 Puntos)", fontsize=12, fontweight="bold")
ax2.set_xlabel("Temperatura T (K)", fontsize=11, fontweight="bold")
ax2.set_ylabel(r"$C_v$ [J/(mol$\cdot$K)]", fontsize=11, fontweight="bold")
ax2.set_ylim(0, 28)
ax2.grid(True, linestyle=":", alpha=0.6)
ax2.legend(loc="lower right", fontsize=9)

plt.tight_layout()
OUTPUT_PNG = "comparativa_termodinamica_einstein_luct.png"
plt.savefig(OUTPUT_PNG, dpi=150)
print(f"[OK] Gráfico '{OUTPUT_PNG}' generado a partir de '{CSV_FILE}'.")
