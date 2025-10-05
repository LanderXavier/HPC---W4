// -*- coding: utf-8 -*-
/**
 * Actividad 5: Comparación de critical, atomic y reduction
 * Evalúa el rendimiento de diferentes métodos de sincronización
 */

#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Uso: %s N threads\n", argv[0]);
        return 1;
    }

    long N = atol(argv[1]);
    int threads = atoi(argv[2]);
    omp_set_num_threads(threads);

    long shared_counter = 0;
    double start, end;

    // Versión con critical
    shared_counter = 0;
    start = omp_get_wtime();
    #pragma omp parallel for
    for (long i = 0; i < N; i++) {
        #pragma omp critical
        {
            shared_counter++;
        }
    }
    end = omp_get_wtime();
    printf("[critical] Resultado=%ld, tiempo=%f s\n", shared_counter, end - start);

    // Versión con atomic
    shared_counter = 0;
    start = omp_get_wtime();
    #pragma omp parallel for
    for (long i = 0; i < N; i++) {
        #pragma omp atomic
        shared_counter++;
    }
    end = omp_get_wtime();
    printf("[atomic]   Resultado=%ld, tiempo=%f s\n", shared_counter, end - start);

     // Versión con reduction
    long sum = 0;
    start = omp_get_wtime();
    #pragma omp parallel for reduction(+:sum)
    for (long i = 0; i < N; i++) {
        sum++;
    }
    end = omp_get_wtime();
    printf("[reduction] Resultado=%ld, tiempo=%f s\n", sum, end - start);

    return 0;
}