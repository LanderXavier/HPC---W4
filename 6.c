// -*- coding: utf-8 -*-
/**
 * Actividad 6: Multiplicación de matrices con diferentes estrategias de paralelización
 * Compara paralelización de un solo bucle vs bucles anidados con collapse
 */

#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

void matrix_multiply_single(int n, int threads) {
    double **A = (double**) malloc(n * sizeof(double*));
    double **B = (double**) malloc(n * sizeof(double*));
    double **C = (double**) malloc(n * sizeof(double*));
    for (int i = 0; i < n; i++) {
        A[i] = (double*) malloc(n * sizeof(double));
        B[i] = (double*) malloc(n * sizeof(double));
        C[i] = (double*) malloc(n * sizeof(double));
    }

    // Inicializar matrices
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            A[i][j] = (i + j) * 0.1;
            B[i][j] = (i - j) * 0.2;
            C[i][j] = 0.0;
        }
    }

    omp_set_num_threads(threads);

    double start = omp_get_wtime();

    // Versión paralela con un solo for externo (i)
    #pragma omp parallel for
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0.0;
            for (int k = 0; k < n; k++) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }

    double end = omp_get_wtime();
    printf("[1-for] n=%d, threads=%d → tiempo=%f s\n", n, threads, end - start);

    for (int i = 0; i < n; i++) {
        free(A[i]); free(B[i]); free(C[i]);
    }
    free(A); free(B); free(C);
}

void matrix_multiply_nested(int n, int threads) {
    double **A = (double**) malloc(n * sizeof(double*));
    double **B = (double**) malloc(n * sizeof(double*));
    double **C = (double**) malloc(n * sizeof(double*));
    for (int i = 0; i < n; i++) {
        A[i] = (double*) malloc(n * sizeof(double));
        B[i] = (double*) malloc(n * sizeof(double));
        C[i] = (double*) malloc(n * sizeof(double));
    }

    // Inicializar matrices
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            A[i][j] = (i + j) * 0.1;
            B[i][j] = (i - j) * 0.2;
            C[i][j] = 0.0;
        }
    }

    omp_set_num_threads(threads);
    omp_set_nested(1);  // Habilitar paralelismo anidado

    double start = omp_get_wtime();

    // Versión paralela con bucles anidados (i y j)
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            double sum = 0.0;
            for (int k = 0; k < n; k++) {
                sum += A[i][k] * B[k][j];
            }
            C[i][j] = sum;
        }
    }

    double end = omp_get_wtime();
    printf("[2-for collapse] n=%d, threads=%d → tiempo=%f s\n", n, threads, end - start);

    for (int i = 0; i < n; i++) {
        free(A[i]); free(B[i]); free(C[i]);
    }
    free(A); free(B); free(C);
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        printf("Uso: %s n threads mode\n", argv[0]);
        printf("mode: 1=un solo bucle paralelo, 2=anidado (collapse)\n");
        return 1;
    }

    int n = atoi(argv[1]);
    int threads = atoi(argv[2]);
    int mode = atoi(argv[3]);

    if (mode == 1)
        matrix_multiply_single(n, threads);
    else if (mode == 2)
        matrix_multiply_nested(n, threads);
    else
        printf("Modo inválido. Usa 1 o 2.\n");

    return 0;
}