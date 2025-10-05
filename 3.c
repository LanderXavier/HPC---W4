// -*- coding: utf-8 -*-
/**
 * Actividad 3: Comparación de schedules en OpenMP
 * Evalúa static, dynamic y guided schedules con carga computacional variable
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

// Función de carga pesada (varía con i)
double heavy_computation(int i) {
    double result = 0.0;
    int iterations = 1000 + (i % 1000);  // carga depende de i
    for (int j = 0; j < iterations; j++) {
        result += sin(i * 0.001) * cos(j * 0.001);
    }
    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 4) {
        printf("Uso: %s N threads schedule_type\n", argv[0]);
        printf("schedule_type: 0=static, 1=dynamic, 2=guided\n");
        return 1;
    }

    int N = atoi(argv[1]);
    int threads = atoi(argv[2]);
    int schedule_type = atoi(argv[3]);

    printf("Numero maximo de hilo soportados por OpenMP: %d\n ", omp_get_max_threads());
    //verificar en el lazo
    omp_set_num_threads(threads);
    #pragma omp parallel
    {
        #pragma omp single
        printf("Se esran usando %d hilos\n", omp_get_num_threads());
    }

    double sum = 0.0;
    double start = omp_get_wtime();

    // Seleccion de scheduling
    // 0=static,por compilador
    if (schedule_type == 0) {
        #pragma omp parallel for reduction(+:sum) schedule(static)
        for (int i = 0; i < N; i++) sum += heavy_computation(i);
    }
    //1=dynamic, probar con otro numero
    else if (schedule_type == 1) {
        #pragma omp parallel for reduction(+:sum) schedule(dynamic,4)
        for (int i = 0; i < N; i++) sum += heavy_computation(i);
    }
    //2=guided,chunk por compilador probar
    else if (schedule_type == 2) {
        #pragma omp parallel for reduction(+:sum) schedule(guided)
        for (int i = 0; i < N; i++) sum += heavy_computation(i);
    }

    double end = omp_get_wtime();

    printf("N=%d, threads=%d, schedule=%d -> tiempo=%f, resultado=%f\n",
           N, threads, schedule_type, end - start, sum);

    return 0;
}