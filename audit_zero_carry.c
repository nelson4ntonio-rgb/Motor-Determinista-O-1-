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
