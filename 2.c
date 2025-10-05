// -*- coding: utf-8 -*-
/**
 * Actividad 2: Comparación de reduction vs condiciones de carrera
 * Demuestra la correcta e incorrecta sincronización en operaciones de suma
 */

#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Uso: %s N threads\n", argv[0]);
        return 1;
    }

    int N = atoi(argv[1]);
    int threads = atoi(argv[2]);

    omp_set_num_threads(threads);

    double *A = (double*)malloc(N * sizeof(double));
    for (int i = 0; i < N; i++) A[i] = 1.0;  // más fácil: suma = N

    double sum;

    // Versión correcta con reduction
    sum = 0.0;
    double start = omp_get_wtime();
    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < N; i++) {
        sum += A[i];
    }
    double end = omp_get_wtime();
    printf("Reduction: sum = %f (tiempo %f s, %d threads)\n", sum, end - start, threads);

    // Versión incorrecta con shared (condición de carrera)
    sum = 0.0;
    start = omp_get_wtime();
    #pragma omp parallel for shared(sum)
    for (int i = 0; i < N; i++) {
        sum += A[i];  // varios hilos escriben a la vez
    }
    end = omp_get_wtime();
    printf("Shared (incorrecta): sum = %f\n", sum);

    // Versión incorrecta con private (no acumula en global)
    sum = 0.0;
    start = omp_get_wtime();
    #pragma omp parallel for private(sum)
    for (int i = 0; i < N; i++) {
        sum += A[i];  // cada hilo tiene su "sum" local → al final se pierde
    }
    end = omp_get_wtime();
    printf("Private (incorrecta): sum = %f\n", sum);

    free(A);
    return 0;
}