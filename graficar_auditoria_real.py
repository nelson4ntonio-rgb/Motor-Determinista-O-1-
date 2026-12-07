import csv
import matplotlib.pyplot as plt

metodos = []
latencias = []

with open("resultados_auditoria.csv", newline="", encoding="utf-8") as f:
    reader = csv.DictReader(f)
    for row in reader:
        metodos.append(row["metodo"].replace(" (", "\n("))
        latencias.append(float(row["ns_por_op"]))

colores = ["#d9534f", "#f0ad4e", "#2e8b57"]

fig, ax = plt.subplots(figsize=(8, 4.8), dpi=150)
barras = ax.bar(metodos, latencias, color=colores, width=0.52, edgecolor="#222222", linewidth=1.2)

ax.set_ylabel("Latencia por Actualización (ns)", fontsize=11, fontweight="bold")
ax.set_title("Auditoría Empírica en Silicio: Latencia por Célula (10.5M ops)", fontsize=12, fontweight="bold")
ax.set_ylim(0, max(latencias) * 1.25)
ax.grid(axis="y", linestyle="--", alpha=0.5)

for bar in barras:
    yval = bar.get_height()
    ax.text(bar.get_x() + bar.get_width() / 2.0, yval + (max(latencias) * 0.03),
            f"{yval:.2f} ns", ha="center", va="bottom", fontsize=10, fontweight="bold")

plt.tight_layout()
plt.savefig("grafico_01_latencia_silicio.png")
print("Gráfico 1 generado: grafico_01_latencia_silicio.png")



# --- Parte 2: Mapa de Memoria L1 (64B) ---
import matplotlib.pyplot as plt
import matplotlib.patches as patches

fig, ax = plt.subplots(figsize=(12, 3.6), dpi=150)

# Colores por tipo de campo dentro de cada célula de 9 bytes
# Bytes 0-5: Coordenadas (x, y, z) | Byte 6: Material | Byte 7: Densidad | Byte 8: Fase
colores_celula = ["#4a90e2"] * 6 + ["#50c878", "#f5a623", "#9b59b6"]
colores_celula_alt = ["#357abd"] * 6 + ["#3da862", "#d98c14", "#81449c"]

for cell_idx in range(7):
    base = cell_idx * 9
    paleta = colores_celula if cell_idx % 2 == 0 else colores_celula_alt
    for b in range(9):
        rect = patches.Rectangle((base + b, 0.35), 1, 0.45,
                                 facecolor=paleta[b], edgecolor="#1a1a1a", linewidth=0.6)
        ax.add_patch(rect)
    # Etiqueta de célula
    ax.text(base + 4.5, 0.86, f"Célula {cell_idx}\n(9B)", ha="center", va="bottom",
            fontsize=8.5, fontweight="bold", color="#222222")
    # Separador fuerte entre células
    ax.plot([base, base], [0.30, 0.85], color="#000000", linewidth=1.6)

# Byte 63: Guarda / Peaje Celda 0
rect_guard = patches.Rectangle((63, 0.35), 1, 0.45,
                               facecolor="#e74c3c", edgecolor="#000000", linewidth=1.2)
ax.add_patch(rect_guard)
ax.text(63.5, 0.86, "G\n1B", ha="center", va="bottom", fontsize=8, fontweight="bold", color="#c0392b")

# Eje de offsets de byte
ax.set_xlim(-0.5, 64.5)
ax.set_ylim(0.0, 1.15)
ax.set_xticks([0, 9, 18, 27, 36, 45, 54, 63, 64])
ax.set_xticklabels(["0", "9", "18", "27", "36", "45", "54", "63", "64"], fontsize=9, fontweight="bold")
ax.set_yticks([])
ax.set_xlabel("Desplazamiento en Línea de Caché L1 (Bytes: 0 a 63)", fontsize=10, fontweight="bold")
ax.set_title("Mapa de Memoria Plana LUCT: Empaquetamiento de 7 Células (63B) + 1B Guarda = 64 Bytes",
             fontsize=11.5, fontweight="bold", pad=10)

# Leyenda inferior
leyenda = [
    patches.Patch(color="#4a90e2", label="Bytes 0–5: Coordenadas (x, y, z)"),
    patches.Patch(color="#50c878", label="Byte 6: Material / Firma"),
    patches.Patch(color="#f5a623", label="Byte 7: Densidad"),
    patches.Patch(color="#9b59b6", label="Byte 8: Fase (mod 7)"),
    patches.Patch(color="#e74c3c", label="Byte 63: Peaje Celda 0 (Alineación L1)")
]
ax.legend(handles=leyenda, loc="lower center", ncol=3, frameon=True, fontsize=8.5, bbox_to_anchor=(0.5, -0.02))

for spine in ["top", "right", "left"]:
    ax.spines[spine].set_visible(False)

plt.tight_layout()
plt.savefig("grafico_02_mapa_memoria_l1_64b.png")
print("Gráfico 2 generado: grafico_02_mapa_memoria_l1_64b.png")
