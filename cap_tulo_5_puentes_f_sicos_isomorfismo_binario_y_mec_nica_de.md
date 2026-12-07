### Capítulo 5: Puentes Físicos, Isomorfismo Binario Absoluto y Mecánica de Ondas del Contenedor

| Metadato | Especificación |
| ------ | ------ |
| **Proyecto** | Informática Cinética (LUCT — Lógica Unificada de Contenedor Toroidal) |
| **Módulo** | Capítulo 5 — Puentes Físicos, Isomorfismo Binario y Geometría de Frontera |
| **Estándar de Código** | ANSI/ISO C99 estricto (-std=c99 -O3 -Wall -Wextra -Werror) |
| **Nivel Epistémico** | **Nivel 1**  (Identidades Algebraicas y Aritmética Binaria) y  **Nivel 3**  (Marcos Interpretativos e Hipótesis Abiertas) |
| **Estado de Auditoría** | **CONFORME PARA PUBLICACIÓN Y REGISTRO DOI** |


--------------------------------------------------------------------------------

##### AVISO METODOLÓGICO Y SEPARACIÓN EPISTÉMICA
Este capítulo opera bajo una distinción categórica estricta para evitar contradicciones dimensionales y epistemológicas:
*   **Nivel 1 (Demostración Formal / Aritmética Cerrada):**  El principio de adimensionalidad (Teorema de Vaschy-Buckingham), la condición de convolución  *zero-carry*  ($\max_k(c_k) < 2$) en productos binarios y la identidad de la serie geométrica $\frac{1}{49} = \sum_{k=1}^{\infty} \frac{2^k}{100^k}$.
*   **Nivel 3 (Marcos Interpretativos e Hipótesis Abiertas):**  La reducción informacional de las unidades compuestas del Sistema Internacional ($\text{A} \to M/T$, $\text{K} \to E^2/T^2$), la analogía mecano-elástica de Hooke aplicada al acarreo de $1/49$ y la lectura circuital de la Tercera Ley de Kepler.
*   **Delimitación de la Gravedad en Unidades SI:**  Conforme al  *Informe Unificado* , la razón $53/54$ se conserva estrictamente como  **proporción geométrica interna del contenedor** . Las lecturas $53/54 \times 10 \approx 9{,}81\text{ m/s}^2$ y $9{,}81 \times 14 \approx 137{,}34$ se declaran como  **coincidencias numéricas dependientes del sistema de unidades humano** , retiradas como derivación física fundamental.

--------------------------------------------------------------------------------

#### 1. Principio de Adimensionalidad y Reducción del Sistema Internacional
##### 1.1 El Contenedor (Invariante) frente a la Medida Humana (Transductor) — Nivel 1
En el estrato computacional puro, las unidades métricas antropocéntricas (metro, segundo, kilogramo) no constituyen propiedades intrínsecas de la red. En estricta concordancia con el  **Teorema de Vaschy-Buckingham** , toda ley física fundamental puede expresarse mediante relaciones entre grupos adimensionales independientes de la escala elegida por el observador:
*   **El Contenedor (Invariante Previo):**  Opera sobre relaciones topológicas y modulares enteras (matriz de $108\text{ bytes}$, grupo $\mathbb{Z}_7^*$, base inercial $8$ y base espacial $9$).
*   **La Medida Humana (Operador Emergente):**  Las unidades del Sistema Internacional (SI) representan la función de transferencia y la resolución de paso del transductor de medición.
##### 1.2 Reducción Informacional del SI a la Tríada Pura — Nivel 3 (Marco de Modelado)
Desde la arquitectura informacional del contenedor, las $7$ unidades básicas del SI se proyectan sobre tres operadores estructurales primarios y cuatro magnitudes derivadas de conteo o flujo:

| Magnitud SI | Unidad | Clasificación SI | Reducción Informacional LUCT | Nivel Epistémico |
| ------ | ------ | ------ | ------ | ------ |
| **Longitud** | $\text{m}$ | Base 1 | **Espacio ($E$, Operador 9):**  Paso discreto en la retícula | Marco estructural |
| **Tiempo** | $\text{s}$ | Base 2 | **Tiempo ($T$, Operador 7 en $\mathbb{Z}_7^*$):**  Reloj cíclico modular | Marco estructural |
| **Masa** | $\text{kg}$ | Base 3 | **Materia ($M$, Operador 8 cúbico):**  Empaquetamiento $2^3 = 8$ | Marco estructural |
| **Corriente Eléctrica** | $\text{A}$ | Base 4 | Caudal de bits por tick: $M / T$ | **Nivel 3 (Convención de modelado)** |
| **Temperatura** | $\text{K}$ | Base 5 | Agitación cinética en canal neutro: $E^2 / T^2$  *(omite factor de masa de $k_B T \sim m v^2$)* | **Nivel 3 (Convención de modelado)** |
| **Cantidad de Sustancia** | $\text{mol}$ | Base 6 | Conteo escalar de registros discretos ($M$) | Conteo adimensional |
| **Intensidad Luminosa** | $\text{cd}$ | Base 7 | Potencia radiante ponderada por sensor biológico ($M \cdot E^2 / T^3$) | Derivada fotométrica |


--------------------------------------------------------------------------------

#### 2. Isomorfismo Binario Absoluto ( *Zero-Carry* ) en Números Maestros (Nivel 1)
##### 2.1 Condición Matemática Formal
Sean dos enteros positivos $a, b \in \mathbb{N}$ con representaciones binarias:

$$
a = \sum_{i=0}^{n} a_i 2^i, \qquad b = \sum_{j=0}^{m} b_j 2^j, \qquad a_i, b_j \in \{0, 1\}
$$

Considérese el polinomio producto sobre $\mathbb{Z}[x]$:

$$
P(x) = \left(\sum_{i=0}^{n} a_i x^i\right)\left(\sum_{j=0}^{m} b_j x^j\right) = \sum_{k=0}^{n+m} c_k x^k, \qquad c_k = \sum_{i+j=k} a_i b_j
$$

donde $c_k$ es la  **convolución discreta**  de los vectores de bits de $a$ y $b$.
***Teorema 5.1 (Condición Zero-Carry).***  La multiplicación de las cadenas binarias leídas como enteros en base $10$ coincide dígito a dígito con la representación binaria del producto en base $2$:

$$
\text{bin}(a)_{10} \times \text{bin}(b)_{10} = \text{bin}(a \cdot b)_{10}
$$

**si y solo si**  ningún coeficiente de la convolución genera acarreo:

$$
\forall k, \quad c_k \in \{0, 1\} \iff \max_k(c_k) < 2
$$

**Demostración.**  Si $c_k < 2$ para todo $k$, entonces al evaluar $P(2) = a \cdot b$ no se produce acarreo binario, de modo que los dígitos de $\text{bin}(a \cdot b)$ son exactamente los coeficientes $c_k$. Al evaluar $P(10) = \text{bin}(a) *{10} \times \text{bin}(b)* {10}$, como $c_k \le 1 < 10$, tampoco se produce acarreo decimal, por lo que los dígitos de ambos productos son idénticos. Recíprocamente, si existe algún $k$ con $c_k \ge 2$, el acarreo en base $2$ altera las posiciones binarias mientras que en base $10$ (para $c_k < 10$) aparece un dígito $\ge 2$, rompiendo la identidad. $\blacksquare$
##### 2.2 Tabla de los 7 Números Maestros y Control Negativo ($3 \times 3$)

| Cruce Operativo | Factor $a$ | Factor $b$ | Producto Base 10 ($\text{bin}(a) *{10} \times \text{bin}(b)* {10}$) | Producto Base 2 ($\text{bin}(a \cdot b)$) | Valor Decimal | Estado  *Zero-Carry* |
| ------ | ------ | ------ | ------ | ------ | ------ | ------ |
| **$7 \times 9$ (Toro)** | $7$ ($111_2$) | $9$ ($1001_2$) | $111 \times 1001 = \mathbf{111111}$ | $63 = \mathbf{111111_2}$ | $63$ | **OK**  ($\max c_k = 1$) |
| **$7 \times 8$ (Engranaje)** | $7$ ($111_2$) | $8$ ($1000_2$) | $111 \times 1000 = \mathbf{111000}$ | $56 = \mathbf{111000_2}$ | $56$ | **OK**  ($\max c_k = 1$) |
| **$6 \times 9$ (Fricción)** | $6$ ($110_2$) | $9$ ($1001_2$) | $110 \times 1001 = \mathbf{110110}$ | $54 = \mathbf{110110_2}$ | $54$ | **OK**  ($\max c_k = 1$) |
| **$5 \times 9$ (Núcleo)** | $5$ ($101_2$) | $9$ ($1001_2$) | $101 \times 1001 = \mathbf{101101}$ | $45 = \mathbf{101101_2}$ | $45$ | **OK**  ($\max c_k = 1$) |
| **$3 \times 9$ (Cubo)** | $3$ ($11_2$) | $9$ ($1001_2$) | $11 \times 1001 = \mathbf{11011}$ | $27 = \mathbf{11011_2}$ | $27$ | **OK**  ($\max c_k = 1$) |
| **$3 \times 5$ (Campo 15)** | $3$ ($11_2$) | $5$ ($101_2$) | $11 \times 101 = \mathbf{1111}$ | $15 = \mathbf{1111_2}$ | $15$ | **OK**  ($\max c_k = 1$) |
| **$8 \times 9$ (Ritmo)** | $8$ ($1000_2$) | $9$ ($1001_2$) | $1000 \times 1001 = \mathbf{1001000}$ | $72 = \mathbf{1001000_2}$ | $72$ | **OK**  ($\max c_k = 1$) |
| **$3 \times 3$ (Control Negativo)** | $3$ ($11_2$) | $3$ ($11_2$) | $11 \times 11 = \mathbf{121}$ | $9 = \mathbf{1001_2}$ | $9$ | **FALLA ESPERADA**  ($c_1 = 2 \ge 2$) |


--------------------------------------------------------------------------------

#### 3. Deformación Elástica en el Autómata y la Serie de $1/49$
##### 3.1 Expansión Geométrica Exacta de $1/49$ (Nivel 1)
Para $r = \frac{2}{100} = 0{,}02 < 1$, la serie geométrica convergente produce la identidad exacta:

$$
\frac{1}{49} = \frac{2}{98} = \frac{2/100}{1 - 2/100} = \sum_{k=1}^{\infty} \frac{2^k}{100^k} = 0{,}\mathbf{02}\,\mathbf{04}\,\mathbf{08}\,\mathbf{16}\,\mathbf{32}\,\mathbf{65}\,\mathbf{30}\,\mathbf{61}\dots
$$

*   **Régimen Lineal sin Acarreo ($k = 1$ a $k = 5$):**  Las potencias $2^1 = 2$, $2^2 = 4$, $2^3 = 8$, $2^4 = 16$ y $2^5 = 32$ son estrictamente menores a $100$, ocupando cada casilla decimal de dos dígitos sin desbordamiento.
*   **Punto de Tensión y Acarreo ($k = 7$):**  En $k = 6$ se aloja $2^6 = 64$, pero en $k = 7$ el término $2^7 = 128$ excede la capacidad de la casilla ($100$). El desborde $+1$ se suma a la casilla izquierda ($k = 6$), transformando el $64$ en  **$65$** .
##### 3.2 Reclasificación de la Analogía con la Ley de Hooke (Nivel 3)
**Nota de Nivel 3:**  La asociación entre el desborde de acarreos en $k = 7$ ($64 + 1 = 65$) y la  **Ley de Hooke**  ($F = -k \Delta x$) constituye una  **analogía mecano-elástica**  para modelar tensión interna en el autómata discreto. No se declara como una derivación dimensional demostrada de la elasticidad continua.

--------------------------------------------------------------------------------

#### 4. Mecánica Celeste y Geometría de Frontera (Nivel 3)
##### 4.1 Tercera Ley de Kepler como Balance de Impedancia
La Tercera Ley de Kepler ($\frac{R^3}{T^2} = G M$) se reinterpreta en el marco informacional como el balance estacionario de una  **línea de transmisión cerrada de corriente alterna** :

$$
\frac{R^3}{T^2} = R \cdot \left(\frac{R}{T}\right)^2 = R \cdot v^2 = G \cdot M
$$

Bajo esta lectura de Nivel 3, las órbitas estables corresponden a carriles resonantes de mínima disipación donde el ciclo cuadrático temporal ($T^2$) balancea el volumen espacial barrido ($R^3$).
##### 4.2 Delimitación de Unidades en la Gravedad ($53/54$)
En la geometría del contenedor de $108\text{ bytes}$, la razón adimensional:

$$
\Phi = \frac{53}{54} \approx 0{,}98148148\dots
$$

define estrictamente el  **límite geométrico de saturación hemisférica**  ($54\text{ bytes}$ por hemisferio frente a la holgura de frontera).
*   **Declaración de Transparencia:**  La lectura escalar $53/54 \times 10 \approx 9{,}81\text{ m/s}^2$ y el producto $9{,}81 \times 14 \approx 137{,}34$ frente a $\alpha^{-1} \approx 137{,}036$ dependen explícitamente del metro y del segundo del SI; al cambiar el sistema de unidades, la coincidencia desaparece. Conforme al  *Informe Unificado* , estas correspondencias quedan  **retiradas como ley física**  y clasificadas como coincidencias numéricas dependientes del sistema métrico del observador.

--------------------------------------------------------------------------------

#### 5. Código C99 Algorítmico y Reproducible (audit_zero_carry.c)
El siguiente programa compila sin advertencias bajo gcc -std=c99 -O3 -Wall -Wextra -Werror, ejecuta la verificación algorítmica real de los $7$ casos maestros y el contraejemplo negativo $3 \times 3$, y exporta los resultados a isomorfismo_binario_luct.csv:
```c
/* audit_zero_carry.c - Verificación algorítmica real de Isomorfismo Zero-Carry (Nivel 1)
 * Compilar: gcc -std=c99 -O3 -Wall -Wextra -Werror audit_zero_carry.c -o audit_zero_carry
 */
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

/* Convierte un entero binario a su lectura como número decimal (ej: 7 -> 111_10) */
static uint64_t bin_como_decimal(uint32_t n) {
    uint64_t res = 0, pot10 = 1;
    while (n > 0) {
        if (n & 1u) res += pot10;
        n >>= 1;
        pot10 *= 10u;
    }
    return res;
}

/* Verifica algorítmicamente si (bin(a)_10 * bin(b)_10) == bin(a * b)_10 */
static bool verificar_zero_carry(uint32_t a, uint32_t b, uint64_t *prod_dec_bin, uint64_t *prod_bin_real) {
    uint64_t a_b10 = bin_como_decimal(a);
    uint64_t b_b10 = bin_como_decimal(b);
    *prod_dec_bin  = a_b10 * b_b10;
    *prod_bin_real = bin_como_decimal(a * b);
    return (*prod_dec_bin == *prod_bin_real);
}

int main(void) {
    const struct { const char *nombre; uint32_t a, b; } casos[] = {
        {"7x9 (Toro)",      7, 9},
        {"7x8 (Engranaje)", 7, 8},
        {"6x9 (Friccion)",  6, 9},
        {"5x9 (Nucleo)",    5, 9},
        {"3x9 (Cubo)",      3, 9},
        {"3x5 (Campo 15)",  3, 5},
        {"8x9 (Ritmo)",     8, 9}
    };

    int n = (int)(sizeof(casos) / sizeof(casos[0]));
    int ok = 0;

    printf("========================================================================\n");
    printf(" AUDITORÍA REAL DE ISOMORFISMO ZERO-CARRY (NIVEL 1 - C99 DETERMINISTA)\n");
    printf("========================================================================\n");

    FILE *fcsv = fopen("isomorfismo_binario_luct.csv", "w");
    if (fcsv) {
        fprintf(fcsv, "cruce,a,b,bin_a,bin_b,producto_b10,producto_b2,zero_carry\n");
    }

    for (int i = 0; i < n; i++) {
        uint64_t p10 = 0, p2 = 0;
        bool valido = verificar_zero_carry(casos[i].a, casos[i].b, &p10, &p2);
        printf("[%s] %-16s | %llu x %llu = %llu (bin=%llu)\n",
               valido ? "OK" : "FALLO", casos[i].nombre,
               (unsigned long long)bin_como_decimal(casos[i].a),
               (unsigned long long)bin_como_decimal(casos[i].b),
               (unsigned long long)p10, (unsigned long long)p2);
        if (fcsv) {
            fprintf(fcsv, "%s,%u,%u,%llu,%llu,%llu,%llu,%d\n",
                    casos[i].nombre, casos[i].a, casos[i].b,
                    (unsigned long long)bin_como_decimal(casos[i].a),
                    (unsigned long long)bin_como_decimal(casos[i].b),
                    (unsigned long long)p10, (unsigned long long)p2, valido ? 1 : 0);
        }
        if (valido) ok++;
    }

    /* Contraejemplo de control negativo: 3 x 3 = 9 (11 * 11 = 121 != 1001) */
    uint64_t p10_c = 0, p2_c = 0;
    bool control_falla = !verificar_zero_carry(3, 3, &p10_c, &p2_c);
    printf("------------------------------------------------------------------------\n");
    printf("[CONTROL NEGATIVO 3x3] 11 x 11 = %llu != %llu -> %s\n",
           (unsigned long long)p10_c, (unsigned long long)p2_c,
           control_falla ? "DETECCIÓN CORRECTA (ACARREO DETECTADO)" : "ERROR");

    if (fcsv) {
        fprintf(fcsv, "3x3 (Control Negativo),3,3,11,11,%llu,%llu,%d\n",
                (unsigned long long)p10_c, (unsigned long long)p2_c, control_falla ? 0 : 1);
        fclose(fcsv);
        printf("[OK] 'isomorfismo_binario_luct.csv' exportado con cálculo algorítmico real.\n");
    }

    printf("========================================================================\n");
    return (ok == n && control_falla) ? 0 : 1;
}

```

--------------------------------------------------------------------------------

#### 6. Script Python Reproducible (graficar_puentes_isomorfismos.py)
Este script lee obligatoriamente isomorfismo_binario_luct.csv generado por audit_zero_carry.c y aborta con sys.exit(1) si el archivo no existe, produciendo la figura dual comparativa_puentes_isomorfismos.png:
```python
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

```

--------------------------------------------------------------------------------

#### 7. Delimitación Epistémica y Registro Oficial de Negativos
1.  **Negativo N1 (Densidad de ${(3/2)^a (10/7)^b}$ en $\mathbb{N}_0$):**
    *  Refutado algebraicamente en los enteros no negativos porque ambas bases son mayores que $1$ (su ínfimo es $\ge 1$, por lo que no cubre el intervalo $(0, 1)$). Corregido formalmente en $\mathbb{R}^+$ empleando el generador inverso $7/10$ y el Teorema de Kronecker.
2.  **Negativo N3 (Sincronía Orbital Lunar $2\pi$):**
    *  La correlación del ciclo lunar frente al cruce $2\pi$ presenta una discrepancia del  **$0{,}70\%$** , superando el umbral de tolerancia del peaje ($3\text{‰}$). Queda registrada formalmente como correlación estadística débil.
