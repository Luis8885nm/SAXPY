/**
 * @file multiplicacion_matrices.c
 * @brief Práctica 1 de Sistemas Distribuidos: Multiplicación de Matrices (SAXPY).
 *
 * Este programa realiza la multiplicación de dos matrices cuadradas (C = A * B)
 * y mide el tiempo de ejecución para las 6 permutaciones de los bucles de iteración
 * (ijk, ikj, jik, jki, kij, kji).
 *
 * El objetivo es observar cómo el orden de acceso a la memoria afecta el rendimiento
 * debido a la localidad de los datos y el aprovechamiento de la memoria caché.
 *
 * Correcciones sobre el código original:
 * - Se corrigieron errores de sintaxis y declaración de variables.
 * - Se declararon y asignaron memoria para las 3 matrices (A, B y C).
 * - Se implementó un menú para seleccionar el tamaño de la matriz.
 * - Se añadieron las opciones para matrices de 5000x5000 y 10000x10000.
 * - Se implementaron las 6 variaciones de los bucles.
 * - Se añadió la liberación de memoria para evitar fugas (memory leaks).
 * - Se usan floats en lugar de ints, lo cual es más común en operaciones SAXPY.
 */

#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

// Prototipos de funciones
void get_walltime(double *wcTime);
float** allocate_matrix(int n);
void free_matrix(float **matrix, int n);
void initialize_matrices(float **a, float **b, float **c, int n);
void reset_matrix_c(float **c, int n);

int main(int argc, char* argv[]) {
    int i, j, k, n = 0;
    int choice = 0;
    
    float **matrizA, **matrizB, **matrizC;
    double startTime, endTime;

    // Menú para seleccionar el tamaño de la matriz
    printf("-----------------------------------------------------------\n");
    printf("Práctica 1: Multiplicación de Matrices y Optimización de Caché\n");
    printf("-----------------------------------------------------------\n");
    printf("Selecciona el tamaño de las matrices cuadradas (N x N):\n");
    printf("1. 100 x 100\n");
    printf("2. 500 x 500\n");
    printf("3. 1000 x 1000\n");
    printf("4. 5000 x 5000 (puede tardar y consumir mucha RAM)\n");
    printf("5. 10000 x 10000 (puede tardar mucho y consumir >3GB de RAM)\n");
    printf("Opción: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1: n = 100; break;
        case 2: n = 500; break;
        case 3: n = 1000; break;
        case 4: n = 5000; break;
        case 5: n = 10000; break;
        default:
            printf("Opción no válida.\n");
            return 1;
    }

    printf("\nTrabajando con matrices de %d x %d...\n\n", n, n);

    // --- 1. Asignación de memoria ---
    matrizA = allocate_matrix(n);
    matrizB = allocate_matrix(n);
    matrizC = allocate_matrix(n);

    // --- 2. Llenado de matrices ---
    get_walltime(&startTime);
    initialize_matrices(matrizA, matrizB, matrizC, n);
    get_walltime(&endTime);
    printf("Tiempo de llenado de matrices: %f s\n", endTime - startTime);
    printf("-----------------------------------------------------------\n");

    // --- 3. Multiplicación con diferentes órdenes de bucles ---

    // Método IJK
    reset_matrix_c(matrizC, n);
    get_walltime(&startTime);
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            for (k = 0; k < n; k++) {
                matrizC[i][j] += matrizA[i][k] * matrizB[k][j];
            }
        }
    }
    get_walltime(&endTime);
    printf("Tiempo método IJK: %f s\n", endTime - startTime);

    // Método IKJ
    reset_matrix_c(matrizC, n);
    get_walltime(&startTime);
    for (i = 0; i < n; i++) {
        for (k = 0; k < n; k++) {
            for (j = 0; j < n; j++) {
                matrizC[i][j] += matrizA[i][k] * matrizB[k][j];
            }
        }
    }
    get_walltime(&endTime);
    printf("Tiempo método IKJ: %f s\n", endTime - startTime);

    // Método JIK
    reset_matrix_c(matrizC, n);
    get_walltime(&startTime);
    for (j = 0; j < n; j++) {
        for (i = 0; i < n; i++) {
            for (k = 0; k < n; k++) {
                matrizC[i][j] += matrizA[i][k] * matrizB[k][j];
            }
        }
    }
    get_walltime(&endTime);
    printf("Tiempo método JIK: %f s\n", endTime - startTime);

    // Método JKI
    reset_matrix_c(matrizC, n);
    get_walltime(&startTime);
    for (j = 0; j < n; j++) {
        for (k = 0; k < n; k++) {
            for (i = 0; i < n; i++) {
                matrizC[i][j] += matrizA[i][k] * matrizB[k][j];
            }
        }
    }
    get_walltime(&endTime);
    printf("Tiempo método JKI: %f s\n", endTime - startTime);

    // Método KIJ
    reset_matrix_c(matrizC, n);
    get_walltime(&startTime);
    for (k = 0; k < n; k++) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                matrizC[i][j] += matrizA[i][k] * matrizB[k][j];
            }
        }
    }
    get_walltime(&endTime);
    printf("Tiempo método KIJ: %f s\n", endTime - startTime);
    
    // Método KJI
    reset_matrix_c(matrizC, n);
    get_walltime(&startTime);
    for (k = 0; k < n; k++) {
        for (j = 0; j < n; j++) {
            for (i = 0; i < n; i++) {
                matrizC[i][j] += matrizA[i][k] * matrizB[k][j];
            }
        }
    }
    get_walltime(&endTime);
    printf("Tiempo método KJI: %f s\n", endTime - startTime);
    printf("-----------------------------------------------------------\n");


    // --- 4. Liberación de memoria ---
    free_matrix(matrizA, n);
    free_matrix(matrizB, n);
    free_matrix(matrizC, n);

    return 0;
}

/**
 * @brief Obtiene el tiempo actual del sistema (wall clock time).
 * @param wcTime Puntero a un double donde se almacenará el tiempo.
 */
void get_walltime(double *wcTime) {
    struct timeval tp;
    gettimeofday(&tp, NULL);
    *wcTime = (tp.tv_sec + tp.tv_usec / 1000000.0);
}

/**
 * @brief Asigna memoria para una matriz cuadrada de tamaño n x n.
 * @param n El tamaño de la matriz.
 * @return Puntero a la matriz asignada.
 */
float** allocate_matrix(int n) {
    int i;
    float **matrix = (float **)malloc(n * sizeof(float *));
    if (matrix == NULL) {
        printf("Error al asignar memoria para las filas.\n");
        exit(1);
    }
    for (i = 0; i < n; i++) {
        matrix[i] = (float *)malloc(n * sizeof(float));
        if (matrix[i] == NULL) {
            printf("Error al asignar memoria para las columnas en la fila %d.\n", i);
            exit(1);
        }
    }
    return matrix;
}

/**
 * @brief Libera la memoria asignada a una matriz.
 * @param matrix La matriz a liberar.
 * @param n El tamaño de la matriz.
 */
void free_matrix(float **matrix, int n) {
    int i;
    for (i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);
}

/**
 * @brief Inicializa las matrices A y B con valores aleatorios y C con ceros.
 * @param a Matriz A.
 * @param b Matriz B.
 * @param c Matriz C.
 * @param n El tamaño de las matrices.
 */
void initialize_matrices(float **a, float **b, float **c, int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            a[i][j] = (float)(rand() % 10);
            b[i][j] = (float)(rand() % 10);
            c[i][j] = 0.0f;
        }
    }
}

/**
 * @brief Reinicia la matriz de resultados a cero.
 * Es necesario para que cada método de multiplicación parta de las mismas condiciones.
 * @param c Matriz C.
 * @param n El tamaño de la matriz.
 */
void reset_matrix_c(float **c, int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            c[i][j] = 0.0f;
        }
    }
}
