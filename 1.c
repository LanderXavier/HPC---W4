// -*- coding: utf-8 -*-
/**
 * Actividad 1: Operaciones vectoriales y matriz-vector con OpenMP
 * Compara el rendimiento de suma de vectores y multiplicación matriz-vector
 * usando diferentes números de hilos con schedule dinámico.
 */

#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

void vector_addition(int n) {
    double *A = (double*)malloc(n * sizeof(double));
    double *B = (double*)malloc(n * sizeof(double));
    double *C = (double*)malloc(n * sizeof(double));

    for (int i = 0; i < n; i++) {
        A[i] = i * 0.5;
        B[i] = i * 0.25;
    }

    double start = omp_get_wtime();

    // Paralelo con OpenMP
    #pragma omp parallel for schedule(dynamic,8)
    for (int i = 0; i < n; i++) {
        C[i] = A[i] + B[i];
    }

    double end = omp_get_wtime();
    printf("Vector addition (n=%d) took %f seconds with %d threads\n",
           n, end - start, omp_get_max_threads());

    free(A); free(B); free(C);
}

void matrix_vector_mult(int n) {
    double **M = (double**)malloc(n * sizeof(double*));
    for (int i = 0; i < n; i++) M[i] = (double*)malloc(n * sizeof(double));
    double *V = (double*)malloc(n * sizeof(double));
    double *R = (double*)malloc(n * sizeof(double));

    for (int i = 0; i < n; i++) {
        V[i] = i * 0.1;
        for (int j = 0; j < n; j++) {
            M[i][j] = (i + j) * 0.01;
        }
    }

    double start = omp_get_wtime();

    // Paralelo con OpenMP
    #pragma omp parallel for schedule(dynamic,8)
    for (int i = 0; i < n; i++) {
        R[i] = 0;
        for (int j = 0; j < n; j++) {
            R[i] += M[i][j] * V[j];
        }
    }

    double end = omp_get_wtime();
    printf("Matrix-vector mult (n=%d) took %f seconds with %d threads\n",
           n, end - start, omp_get_max_threads());

    for (int i = 0; i < n; i++) free(M[i]);
    free(M); free(V); free(R);
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Usage: %s n threads\n", argv[0]);
        return 1;
    }
    int n = atoi(argv[1]);
    int threads = atoi(argv[2]);

    omp_set_num_threads(threads);

    vector_addition(n);
    matrix_vector_mult(n);

    return 0;
}