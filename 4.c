// -*- coding: utf-8 -*-
/**
 * Actividad 4: Paralelismo con sections de OpenMP
 * Ejecuta tareas independientes en paralelo usando diferentes números de hilos
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>

// Simulación de tareas pesadas
void task1() {
    double s = 0;
    for (long i = 0; i < 50000000; i++) {
        s += sin(i * 0.001);
    }
    printf("Task 1 completada (resultado=%f)\n", s);
}

void task2() {
    double s = 0;
    for (long i = 0; i < 70000000; i++) {
        s += cos(i * 0.001);
    }
    printf("Task 2 completada (resultado=%f)\n", s);
}

void task3() {
    double s = 0;
    for (long i = 0; i < 90000000; i++) {
        s += tan(i * 0.0001);
    }
    printf("Task 3 completada (resultado=%f)\n", s);
}

void task4() {
    double s = 0;
    for (long i = 0; i < 60000000; i++) {
        s += sqrt(i * 0.5);
    }
    printf("Task 4 completada (resultado=%f)\n", s);
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Uso: %s threads num_tasks\n", argv[0]);
        return 1;
    }

    int threads = atoi(argv[1]);
    int num_tasks = atoi(argv[2]);  // cuántas tareas correr (2, 3 o 4)
   printf("Numero maximo de hilo soportados por OpenMP: %d\n ", omp_get_max_threads());
    omp_set_num_threads(threads);
    printf("Se usaran %d hilos\n", threads);
    #pragma omp parallel
    {
        #pragma omp single
        printf("Se esran usando %d hilos\n", omp_get_num_threads());
    }

    double start = omp_get_wtime();

    #pragma omp parallel
    {

        #pragma omp sections
        {
            #pragma omp section
            if (num_tasks >= 1) task1();

            #pragma omp section
            if (num_tasks >= 2) task2();

            #pragma omp section
            if (num_tasks >= 3) task3();

            #pragma omp section
            if (num_tasks >= 4) task4();
        }
    }

    double end = omp_get_wtime();
    printf("Ejecucion con %d hilos y %d tareas -> tiempo=%f s\n",
           threads, num_tasks, end - start);

    return 0;
}