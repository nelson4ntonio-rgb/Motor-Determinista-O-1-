#!/usr/bin/env bash
# reproducir.sh - Verificación Determinista Completa del Núcleo LUCT v0.1 (Capítulos 1 a 7)
set -euo pipefail

LOG_FILE="RESULTADOS_DE_REFERENCIA.txt"
exec > >(tee "$LOG_FILE") 2>&1

echo "=== 1. COMPILACIÓN ESTRICTA C99 (-std=c99 -O3 -Wall -Wextra -Werror) ==="
gcc -std=c99 -O3 -Wall -Wextra -Werror audit_kernel_v1.c -o audit_kernel_v1
gcc -std=c99 -O3 -Wall -Wextra -Werror fhp_poiseuille.c -o fhp_poiseuille -lm
gcc -std=c99 -O3 -Wall -Wextra -Werror luct_einstein_lut.c -o luct_einstein_lut -lm
gcc -std=c99 -O3 -Wall -Wextra -Werror test_luct_storage.c -o test_luct_storage
gcc -std=c99 -O3 -Wall -Wextra -Werror audit_zero_carry.c -o audit_zero_carry
gcc -std=c99 -O3 -Wall -Wextra -Werror test_aplicaciones_frontera.c -o test_aplicaciones_frontera -lm

echo "=== 2. EJECUCIÓN DE BENCHMARKS EN SILICIO ==="
./audit_kernel_v1
./fhp_poiseuille
./luct_einstein_lut
./test_luct_storage
./audit_zero_carry
./test_aplicaciones_frontera

echo "=== 3. GENERACIÓN DE GRÁFICOS DESDE CSV REALES ==="
python3 graficar_auditoria_real.py
python3 graficar_poiseuille.py
python3 graficar_termodinamica.py
python3 graficar_compresion.py
python3 graficar_puentes_isomorfismos.py
python3 graficar_aplicaciones_fronteras.py

echo "=== 4. SELLADO CRIPTOGRÁFICO TOTAL (CÓDIGO, DATOS, GRÁFICOS Y CAPÍTULOS 1-7) ==="
sha256sum reproducir.sh "$LOG_FILE" *.c *.py *.csv *.png *.md > SHA256SUMS.txt
sha256sum -c SHA256SUMS.txt

echo "[OK] Paquete LUCT v0.1 (Capítulos 1-7) verificado y sellado criptográficamente."
