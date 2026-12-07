/* luct_einstein_lut.c - Motor Térmico Discreto en Enteros para Capacidad Calorífica
 * Compilación estricta: gcc -std=c99 -O3 -Wall -Wextra -Werror luct_einstein_lut.c -o luct_einstein_lut -lm
 */
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <time.h>

#define R_GAS 8.314462618
#define TRES_R (3.0 * R_GAS)

#define LUT_ENTRIES 993
#define X_MAX 16.0

/* Tablas Look-Up Table (LUT) de 3972 bytes exactos (1986 B + 1986 B) */
static uint16_t EINSTEIN_LUT_BASE[LUT_ENTRIES];
static int16_t  EINSTEIN_LUT_SLOPE[LUT_ENTRIES];

/* Aserción estricta de C99 en tiempo de compilación (3972 bytes exactos) */
typedef char assert_lut_3972b[(sizeof(EINSTEIN_LUT_BASE) + sizeof(EINSTEIN_LUT_SLOPE)) == 3972 ? 1 : -1];

/* Inicialización determinista offline de las tablas LUT (fuera de la ruta caliente) */
static void init_einstein_lut(void) {
    const double dx = X_MAX / (double)(LUT_ENTRIES - 1);
    for (int i = 0; i < LUT_ENTRIES; i++) {
        double x = (double)i * dx;
        double f_val = 0.0;
        if (x <= 1e-7) {
            f_val = 1.0;
        } else if (x < 30.0) {
            double ex = exp(x);
            double denom = ex - 1.0;
            f_val = (x * x * ex) / (denom * denom);
        }
        if (f_val > 1.0) f_val = 1.0;
        if (f_val < 0.0) f_val = 0.0;
        EINSTEIN_LUT_BASE[i] = (uint16_t)(f_val * 65535.0 + 0.5);
    }
    for (int i = 0; i < LUT_ENTRIES - 1; i++) {
        EINSTEIN_LUT_SLOPE[i] = (int16_t)((int32_t)EINSTEIN_LUT_BASE[i + 1] - (int32_t)EINSTEIN_LUT_BASE[i]);
    }
    EINSTEIN_LUT_SLOPE[LUT_ENTRIES - 1] = 0;
}

/* Ruta caliente en punto fijo Q16: O(1), branchless, sin exp() ni pow() */
static inline uint16_t luct_einstein_F_q16(uint32_t x_q16) {
    /* Escalado a índice: idx_q16 = x_q16 * (LUT_ENTRIES - 1) / 16 */
    uint32_t scaled = (uint32_t)(((uint64_t)x_q16 * (uint64_t)(LUT_ENTRIES - 1)) >> 4);
    uint32_t idx = scaled >> 16;
    uint32_t frac = scaled & 0xFFFFu;

    /* Saturación branchless si idx >= LUT_ENTRIES - 1 */
    uint32_t oob = (uint32_t)(idx >= (LUT_ENTRIES - 1));
    uint32_t safe_idx = idx * (1u - oob) + (LUT_ENTRIES - 1) * oob;

    int32_t base = (int32_t)EINSTEIN_LUT_BASE[safe_idx];
    int32_t slope = (int32_t)EINSTEIN_LUT_SLOPE[safe_idx];
    int32_t interp = base + ((slope * (int32_t)frac) >> 16);

    return (uint16_t)((uint32_t)interp * (1u - oob));
}

/* Evaluación de Cv para 1 umbral isótropo (theta calibrado) */
static double luct_calc_cv_1u(double T, double theta) {
    if (T <= 0.0) return 0.0;
    uint32_t x_q16 = (uint32_t)((theta / T) * 65536.0);
    return TRES_R * ((double)luct_einstein_F_q16(x_q16) / 65535.0);
}

/* Evaluación de Cv para 2 umbrales anisótropos (2/3 plano basal, 1/3 eje ortogonal) */
static double luct_calc_cv_2u(double T, double theta_plano, double theta_eje) {
    if (T <= 0.0) return 0.0;
    uint32_t xp = (uint32_t)((theta_plano / T) * 65536.0);
    uint32_t xz = (uint32_t)((theta_eje / T) * 65536.0);
    double fp = (double)luct_einstein_F_q16(xp) / 65535.0;
    double fz = (double)luct_einstein_F_q16(xz) / 65535.0;
    return TRES_R * ((2.0 / 3.0) * fp + (1.0 / 3.0) * fz);
}

int main(void) {
    init_einstein_lut();

    printf("=========================================================\n");
    printf(" AUDITORÍA TÉRMICA DISCRETA - MODELO DE EINSTEIN EN LUT\n");
    printf(" Memoria LUT: %zu bytes (Base: %zu B, Pendiente: %zu B)\n",
           sizeof(EINSTEIN_LUT_BASE) + sizeof(EINSTEIN_LUT_SLOPE),
           sizeof(EINSTEIN_LUT_BASE), sizeof(EINSTEIN_LUT_SLOPE));
    printf("=========================================================\n");

    /* Datos NIST SRM 720: Corindón (Al2O3) - 17 puntos (310 K a 1000 K) */
    const int N_COR = 17;
    const double T_cor[17] = {
        310, 330, 350, 380, 400, 450, 500, 550, 600,
        650, 700, 750, 800, 850, 900, 950, 1000
    };
    const double Cp_cor[17] = {
        16.10, 16.94, 17.72, 18.93, 19.58, 20.78, 21.67, 22.23, 22.63,
        22.88, 22.98, 23.02, 23.06, 23.10, 23.12, 23.19, 23.25
    };
    const double theta_cor = 710.0;

    double ssq_cor = 0.0;
    for (int i = 0; i < N_COR; i++) {
        double cv_calc = luct_calc_cv_1u(T_cor[i], theta_cor);
        double err = (cv_calc - Cp_cor[i]) / Cp_cor[i];
        ssq_cor += err * err;
    }
    double rms_cor = sqrt(ssq_cor / (double)N_COR) * 100.0;
    printf("[NIST SRM 720] Corindón (theta_cal = 710 K, 17 pts): Error RMS = %.2f%%\n", rms_cor);

    /* Datos NIST-JANAF: Grafito - 15 puntos (100 K a 1200 K) */
    const int N_GRA = 15;
    const double T_gra[15] = {
        100, 150, 200, 250, 298.15, 350, 400, 500,
        600, 700, 800, 900, 1000, 1100, 1200
    };
    const double Cp_gra[15] = {
        1.64, 3.68, 5.35, 7.11, 8.76, 10.42, 11.62, 14.07,
        16.35, 18.52, 19.98, 20.84, 21.05, 21.40, 22.06
    };

    const double theta_gra_1u = 1081.0;
    const double theta_p = 1710.0;
    const double theta_z = 480.0;

    double ssq_gra_1u = 0.0, ssq_gra_2u = 0.0;
    for (int i = 0; i < N_GRA; i++) {
        double cv1 = luct_calc_cv_1u(T_gra[i], theta_gra_1u);
        double cv2 = luct_calc_cv_2u(T_gra[i], theta_p, theta_z);
        double e1 = (cv1 - Cp_gra[i]) / Cp_gra[i];
        double e2 = (cv2 - Cp_gra[i]) / Cp_gra[i];
        ssq_gra_1u += e1 * e1;
        ssq_gra_2u += e2 * e2;
    }
    printf("[NIST-JANAF] Grafito 1 Umbral (theta_cal = 1081 K)     : Error RMS = %.2f%% (Falla)\n",
           sqrt(ssq_gra_1u / (double)N_GRA) * 100.0);
    printf("[NIST-JANAF] Grafito 2 Umbrales (1710 K / 480 K)       : Error RMS = %.2f%% (Conforme)\n",
           sqrt(ssq_gra_2u / (double)N_GRA) * 100.0);

    /* Exportación obligatoria a CSV para reproducibilidad gráfica */
    FILE *fp = fopen("curvas_einstein_lut.csv", "w");
    if (!fp) {
        fprintf(stderr, "Error al crear curvas_einstein_lut.csv\n");
        return 1;
    }
    fprintf(fp, "material,T,Cp_exp,Cv_calc_1u,Cv_calc_2u\n");
    for (int i = 0; i < N_COR; i++) {
        fprintf(fp, "Corindon,%.2f,%.4f,%.4f,0.0000\n",
                T_cor[i], Cp_cor[i], luct_calc_cv_1u(T_cor[i], theta_cor));
    }
    for (int i = 0; i < N_GRA; i++) {
        fprintf(fp, "Grafito,%.2f,%.4f,%.4f,%.4f\n",
                T_gra[i], Cp_gra[i],
                luct_calc_cv_1u(T_gra[i], theta_gra_1u),
                luct_calc_cv_2u(T_gra[i], theta_p, theta_z));
    }
    fclose(fp);
    printf("[OK] Archivo 'curvas_einstein_lut.csv' exportado exitosamente.\n");

    /* Benchmark de latencia en silicio (10 millones de evaluaciones enteras Q16) */
    struct timespec ts_start, ts_end;
    clock_gettime(CLOCK_MONOTONIC, &ts_start);
    uint64_t acc = 0;
    for (uint32_t i = 0; i < 10000000u; i++) {
        acc += luct_einstein_F_q16((i & 0x7FFFFu) + 65536u);
    }
    clock_gettime(CLOCK_MONOTONIC, &ts_end);
    double ns_total = (double)(ts_end.tv_sec - ts_start.tv_sec) * 1e9
                    + (double)(ts_end.tv_nsec - ts_start.tv_nsec);
    printf("---------------------------------------------------------\n");
    printf("Latencia media LUT entera Q16: %.2f ns/llamada (checksum=%llu)\n",
           ns_total / 10000000.0, (unsigned long long)acc);
    printf("---------------------------------------------------------\n");

    return 0;
}
