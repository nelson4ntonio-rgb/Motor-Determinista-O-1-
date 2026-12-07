/* luct_kernel_c99.c
 * Kernel LUCT Branchless de 9 Bytes empaquetado en Línea L1 de 64 Bytes.
 * Compilar: gcc -std=c99 -O3 -Wall -Wextra -march=native luct_kernel_c99.c -o luct_kernel_c99
 * Verificar 0 ramas: objdump -d luct_kernel_c99 | awk '/<luct_step_branchless>:/,/^$/'
 */
#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

#define FILTRO_CONFINAMIENTO 0x7Fu

#pragma pack(push, 1)
/* Unidad elemental de 9 bytes sin padding */
typedef struct {
    int16_t x;         /* Bytes 0-1: Coordenada discreta X */
    int16_t y;         /* Bytes 2-3: Coordenada discreta Y */
    int16_t z;         /* Bytes 4-5: Coordenada discreta Z */
    uint8_t material;  /* Byte 6:    Estado / firma de bits */
    uint8_t densidad;  /* Byte 7:    Compactación / conteo  */
    uint8_t fase;      /* Byte 8:    Reloj modular en Z_7*  */
} Celula9B;

/* Contenedor canónico de 108 bytes (12 x 9, partición 54/54) */
typedef struct {
    Celula9B hemisferio_sup[6]; /* 54 bytes: potencial / conducción */
    Celula9B hemisferio_inf[6]; /* 54 bytes: masa / retención       */
} Contenedor108B;

/* Bloque plano alineado a línea de caché L1 de 64 bytes */
typedef struct {
    Celula9B celulas[7]; /* 63 bytes útiles (7 x 9B)         */
    uint8_t  peaje_c0;   /*  1 byte de guarda / alineación   */
} __attribute__((aligned(64))) BloqueL1_64B;
#pragma pack(pop)

/* Aserciones estrictas en tiempo de compilación (C99) */
typedef char assert_celula_9b[sizeof(Celula9B) == 9 ? 1 : -1];
typedef char assert_bloque_64b[sizeof(BloqueL1_64B) == 64 ? 1 : -1];
typedef char assert_matriz_108b[sizeof(Contenedor108B) == 108 ? 1 : -1];

/* Núcleo de transición branchless total (0 saltos condicionales) */
__attribute__((noinline))
void luct_step_branchless(Celula9B *restrict c, uint8_t mascara_fase) {
    /* 1. Avance de fase mod 7 mediante máscara sin signo (0 UB) */
    uint8_t f = (uint8_t)(c->fase + 1u);
    uint8_t mask_reset = (uint8_t)(0u - (uint8_t)(f >= 7u));
    c->fase = (uint8_t)(f & (uint8_t)(~mask_reset));

    /* 2. Transición bit a bit directa en tabla de verdad discreta */
    uint8_t nuevo_estado = (uint8_t)((c->material ^ mascara_fase) & FILTRO_CONFINAMIENTO);
    uint8_t colision = (uint8_t)(c->material & mascara_fase);
    uint8_t hay_choque = (uint8_t)(0u - (uint8_t)(colision != 0u));

    /* 3. Actualización in-situ de estado, densidad y desplazamiento */
    c->material = nuevo_estado;
    c->densidad = (uint8_t)(c->densidad + (hay_choque & 1u));
    c->y = (int16_t)(c->y - (int16_t)(hay_choque & mask_reset & 1u));
}

/* Línea base 1: Lógica procedural entera con saltos condicionales (if/else) */
__attribute__((noinline))
void baseline_procedural_branching(Celula9B *restrict c, uint8_t mascara_fase) {
    c->fase++;
    int reset = 0;
    if (c->fase >= 7) {
        c->fase = 0;
        reset = 1;
    }
    uint8_t colision = (uint8_t)(c->material & mascara_fase);
    c->material = (uint8_t)((c->material ^ mascara_fase) & FILTRO_CONFINAMIENTO);
    if (colision != 0) {
        c->densidad++;
        if (reset) {
            c->y--;
        }
    }
}

/* Línea base 2: Modelo tradicional en coma flotante (double + ramas) */
typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double masa, densidad, fase;
} CelulaFloat64;

__attribute__((noinline))
void baseline_float64(CelulaFloat64 *restrict c, double impulso) {
    c->fase += 1.0;
    if (c->fase >= 7.0) {
        c->fase = 0.0;
        if (c->masa * impulso > 0.5) {
            c->y -= 1.0;
        }
    }
    if (impulso > 0.25) {
        c->densidad += 1.0 / 8.0;
        c->vy = (c->vy + impulso) * 0.999;
    }
}

static double now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1e9 + (double)ts.tv_nsec;
}

int main(void) {
    const size_t N_BLOQUES = 15000; /* 15.000 x 7 = 105.000 células */
    const size_t N_CELULAS = N_BLOQUES * 7;
    const size_t TICKS = 100;       /* 10.500.000 actualizaciones   */

    BloqueL1_64B *grid_luct = aligned_alloc(64, N_BLOQUES * sizeof(BloqueL1_64B));
    BloqueL1_64B *grid_proc = aligned_alloc(64, N_BLOQUES * sizeof(BloqueL1_64B));
    CelulaFloat64 *grid_flt = calloc(N_CELULAS, sizeof(CelulaFloat64));

    if (!grid_luct || !grid_proc || !grid_flt) {
        fprintf(stderr, "Error de asignación de memoria.\n");
        return 1;
    }

    /* Inicialización determinista */
    for (size_t b = 0; b < N_BLOQUES; b++) {
        grid_luct[b].peaje_c0 = 0;
        grid_proc[b].peaje_c0 = 0;
        for (size_t k = 0; k < 7; k++) {
            uint8_t sem = (uint8_t)((b * 7 + k) & 0xFFu);
            Celula9B init = { 0, 100, 0, sem, 10, (uint8_t)(sem % 7u) };
            grid_luct[b].celulas[k] = init;
            grid_proc[b].celulas[k] = init;
            grid_flt[b * 7 + k].masa = (double)(sem + 1);
            grid_flt[b * 7 + k].y = 100.0;
        }
    }

    /* 1. Benchmark LUCT Branchless (L1 64B Streaming) */
    double t0 = now_ns();
    for (size_t t = 0; t < TICKS; t++) {
        uint8_t m = (uint8_t)((t * 73u + 19u) & 0xFFu);
        for (size_t b = 0; b < N_BLOQUES; b++) {
            for (size_t k = 0; k < 7; k++) {
                luct_step_branchless(&grid_luct[b].celulas[k], m);
            }
        }
    }
    double ns_luct = (now_ns() - t0) / (double)(N_CELULAS * TICKS);

    /* 2. Benchmark Lógica Procedural con Saltos */
    double t1 = now_ns();
    for (size_t t = 0; t < TICKS; t++) {
        uint8_t m = (uint8_t)((t * 73u + 19u) & 0xFFu);
        for (size_t b = 0; b < N_BLOQUES; b++) {
            for (size_t k = 0; k < 7; k++) {
                baseline_procedural_branching(&grid_proc[b].celulas[k], m);
            }
        }
    }
    double ns_proc = (now_ns() - t1) / (double)(N_CELULAS * TICKS);

    /* 3. Benchmark Flotante Tradicional (double) */
    double t2 = now_ns();
    for (size_t t = 0; t < TICKS; t++) {
        double imp = (double)((t * 73u + 19u) & 0xFFu) / 255.0;
        for (size_t i = 0; i < N_CELULAS; i++) {
            baseline_float64(&grid_flt[i], imp);
        }
    }
    double ns_flt = (now_ns() - t2) / (double)(N_CELULAS * TICKS);

    /* Verificación de equivalencia bit a bit (Checksum) */
    uint64_t chk_luct = 0, chk_proc = 0;
    for (size_t b = 0; b < N_BLOQUES; b++) {
        for (size_t k = 0; k < 7; k++) {
            chk_luct += grid_luct[b].celulas[k].material + grid_luct[b].celulas[k].densidad + (uint16_t)grid_luct[b].celulas[k].y;
            chk_proc += grid_proc[b].celulas[k].material + grid_proc[b].celulas[k].densidad + (uint16_t)grid_proc[b].celulas[k].y;
        }
    }

    printf("=== AUDITORÍA EN SILICIO: KERNEL LUCT C99 ===\n");
    printf("sizeof(Celula9B)       = %zu bytes\n", sizeof(Celula9B));
    printf("sizeof(BloqueL1_64B)   = %zu bytes (7 x 9B + 1B guarda)\n", sizeof(BloqueL1_64B));
    printf("sizeof(Contenedor108B) = %zu bytes (12 x 9B)\n", sizeof(Contenedor108B));
    printf("Equivalencia Checksum  = %s (%llu == %llu)\n",
           (chk_luct == chk_proc) ? "VERIFICADA" : "ERROR",
           (unsigned long long)chk_luct, (unsigned long long)chk_proc);
    printf("Latencia LUCT 9B       = %.3f ns/op\n", ns_luct);
    printf("Latencia Procedural    = %.3f ns/op\n", ns_proc);
    printf("Latencia Float64       = %.3f ns/op\n", ns_flt);

    FILE *fp = fopen("resultados_auditoria.csv", "w");
    if (fp) {
        fprintf(fp, "metodo,ns_por_op\n");
        fprintf(fp, "Flotante Tradicional (double),%.4f\n", ns_flt);
        fprintf(fp, "Lógica Procedural (if/else),%.4f\n", ns_proc);
        fprintf(fp, "LUCT Kernel C99 (9B Branchless),%.4f\n", ns_luct);
        fclose(fp);
        printf("Resultados exportados a: resultados_auditoria.csv\n");
    }

    free(grid_luct);
    free(grid_proc);
    free(grid_flt);
    return 0;
}
