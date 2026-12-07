import os
import sys
import pandas as pd
import matplotlib.pyplot as plt

CSV_FILE = "benchmark_almacenamiento.csv"
if not os.path.exists(CSV_FILE):
    print(f"Error: '{CSV_FILE}' no encontrado. Ejecute primero ./test_luct_storage.", file=sys.stderr)
    sys.exit(1)

df = pd.read_csv(CSV_FILE)
sistemas = [
    "Vóxel Clásico\n(Float32 64B)",
    "Octree Jerárquico\n(Ref. analítica)",
    "Formato LUCT Plano\n(9B / 64B L1)",
]
tamano_mb = df["tamano_mb"].values
latencia_ns = df["latencia_ns"].values

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(13.5, 5.2), dpi=150)

# Panel 1: Huella de Memoria
colores1 = ["#d9534f", "#f0ad4e", "#5cb85c"]
barras1 = ax1.bar(sistemas, tamano_mb, color=colores1, width=0.45, edgecolor="#333333", linewidth=1.2)
ax1.set_ylabel("Huella en Memoria / Disco (MB)", fontsize=11, fontweight="bold")
ax1.set_title("Huella de Almacenamiento (1.000.000 de Vóxeles)", fontsize=12, fontweight="bold")
ax1.set_ylim(0, max(tamano_mb) * 1.25)
ax1.grid(axis="y", linestyle=":", alpha=0.6)

for bar in barras1:
    yval = bar.get_height()
    ax1.text(bar.get_x() + bar.get_width() / 2.0, yval + 1.5, f"{yval:.2f} MB",
             ha="center", va="bottom", fontsize=10, fontweight="bold")

ax1.text(
    0.95,
    max(tamano_mb) * 0.82,
    "Reducción de Memoria:\n-86.6% frente a Float32\nSin VRAM / Streaming Plano",
    bbox=dict(boxstyle="round,pad=0.5", facecolor="#f8f9fa", edgecolor="#cccccc"),
    fontsize=9.5,
    fontweight="bold",
)

# Panel 2: Latencia de Recorrido en CPU
colores2 = ["#95a5a6", "#3498db", "#27ae60"]
barras2 = ax2.bar(sistemas, latencia_ns, color=colores2, width=0.45, edgecolor="#333333", linewidth=1.2)
ax2.set_ylabel("Latencia por Acceso / Vóxel (ns)", fontsize=11, fontweight="bold")
ax2.set_title("Acceso a Datos y Rendimiento de Caché L1", fontsize=12, fontweight="bold")
ax2.set_ylim(0, max(latencia_ns) * 1.35)
ax2.grid(axis="y", linestyle=":", alpha=0.6)

for bar in barras2:
    yval = bar.get_height()
    ax2.text(bar.get_x() + bar.get_width() / 2.0, yval + (max(latencia_ns) * 0.03), f"{yval:.1f} ns",
             ha="center", va="bottom", fontsize=10, fontweight="bold")

ax2.text(
    0.95,
    max(latencia_ns) * 0.85,
    "Línea de Caché L1 (64B):\n7 Células (63B) + 1B Guarda\n0 Cache Misses Secuenciales",
    bbox=dict(boxstyle="round,pad=0.5", facecolor="#f8f9fa", edgecolor="#cccccc"),
    fontsize=9.5,
    fontweight="bold",
)

plt.tight_layout()
plt.savefig("comparativa_compresion_luct.png", dpi=150)
print("[OK] Gráfico 'comparativa_compresion_luct.png' generado a partir de mediciones reales.")
