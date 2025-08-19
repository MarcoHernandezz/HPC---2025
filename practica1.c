/*
----------------------------------------------------
  Benemérita Universidad Autónoma de Puebla
  Facultad de Ciencias de la Computación
  Ingeniería en Tecnologías de la Información
  Introducción al Cómputo de Alto Rendimiento
  
  PRÁCTICA 1 : 
  Comparar el tiempo de ejecución entre la multiplicación de
  matrices de forma secuencial y en paralelo, usando hilos.

  Equipo 10:
  
  Hernández Santiesteban Marco Antonio
  Maldonado Morales Andrea Margarita
  Tovar Cruz Guadalupe
----------------------------------------------------  
  */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h> // para poder usar clock

// Estructura para pasar datos a los hilos
typedef struct {
    int **A, **B, **C;
    int fila_inicio, fila_fin;
    int colsA, colsB;
} DatosHilo;

// Funcion que ejecuta cada hilo: calcula parte del producto A * B
void* multiplicar_parcial(void* arg) {
    DatosHilo* datos = (DatosHilo*)arg;

    for (int i = datos->fila_inicio; i < datos->fila_fin; i++) {
        for (int j = 0; j < datos->colsB; j++) {
            datos->C[i][j] = 0;
            for (int k = 0; k < datos->colsA; k++) {
                datos->C[i][j] += datos->A[i][k] * datos->B[k][j];
            }
        }
    }
    return NULL;
}

// Funcion para reservar memoria de la matriz
int** reservar_matriz(int filas, int cols) {
    int** matriz = malloc(filas * sizeof(int*)); // malloc para la asignacion dinamica de la memoria 
    for (int i = 0; i < filas; i++) {
        matriz[i] = malloc(cols * sizeof(int));
    }
    return matriz;
}

// Funcion para liberar memoria de la matriz
void liberar_matriz(int** matriz, int filas) {
    for (int i = 0; i < filas; i++) free(matriz[i]);
    free(matriz); //libera el espacio en memoria que se asignó 
}

int main() {
    char nombre_archivo[100];
    int N1, M1, N2, M2, num_hilos;

    printf("Nombre del archivo: ");
    scanf("%s", nombre_archivo); // usen la ruta completa del directorio donde se encuentre el exe y el archivo

    printf("Numero de hilos a usar: ");
    scanf("%d", &num_hilos);

    FILE* archivo = fopen(nombre_archivo,"r");
    if (!archivo) {
        perror("No se pudo abrir el archivo");
        return 1;
    }

    // Leer primera matriz
    fscanf(archivo, "%d %d", &N1, &M1);
    int** A = reservar_matriz(N1, M1);
    for (int i = 0; i < N1; i++)
        for (int j = 0; j < M1; j++)
            fscanf(archivo, "%d", &A[i][j]);

    // Leer segunda matriz
    fscanf(archivo, "%d %d", &N2, &M2);
    int** B = reservar_matriz(N2, M2);
    for (int i = 0; i < N2; i++)
        for (int j = 0; j < M2; j++)
            fscanf(archivo, "%d", &B[i][j]);

    fclose(archivo);

    // Verificar compatibilidad de las matrices
    if (M1 != N2) {
        printf("Error: matrices incompatibles");
        liberar_matriz(A, N1);
        liberar_matriz(B, N2);
        return 1;
    }

    // Reservar matriz con resultados
    int** C_seq = reservar_matriz(N1, M2);
    int** C_par = reservar_matriz(N1, M2);

    // Multiplicacion secuencial
    clock_t t_inicio = clock();
    for (int i = 0; i < N1; i++) {
        for (int j = 0; j < M2; j++) {
            C_seq[i][j] = 0;
            for (int k = 0; k < M1; k++) {
                C_seq[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    clock_t t_fin = clock();
    double tiempo_seq = (double)(t_fin - t_inicio) / CLOCKS_PER_SEC;

    // Multiplicacion con hilos 
    pthread_t hilos[num_hilos];
    DatosHilo datos[num_hilos];

    int filas_por_hilo = N1 / num_hilos;
    int resto = N1 % num_hilos;

    int fila_actual = 0;
    t_inicio = clock();
    for (int i = 0; i < num_hilos; i++) {
        datos[i].A = A;
        datos[i].B = B;
        datos[i].C = C_par;
        datos[i].colsA = M1;
        datos[i].colsB = M2;
        datos[i].fila_inicio = fila_actual;
        datos[i].fila_fin = fila_actual + filas_por_hilo + (i < resto ? 1 : 0);

        pthread_create(&hilos[i], NULL, multiplicar_parcial, &datos[i]);
        fila_actual = datos[i].fila_fin;
    }

    for (int i = 0; i < num_hilos; i++) {
        pthread_join(hilos[i], NULL);
    }
    t_fin = clock();
    double tiempo_par = (double)(t_fin - t_inicio) / CLOCKS_PER_SEC;

    // Mostrar los resultados
    printf("\nMatriz resultado (secuencial):\n");
    for (int i = 0; i < N1; i++) {
        for (int j = 0; j < M2; j++) {
            printf("%6d ", C_seq[i][j]);
        }
        printf("\n");
    }

    printf("\nMatriz resultado (paralela):\n");
    for (int i = 0; i < N1; i++) {
        for (int j = 0; j < M2; j++) {
            printf("%6d ", C_par[i][j]);
        }
        printf("\n");
    }

    printf("\nTiempo secuencial: %.6f segundos\n", tiempo_seq);
    printf("Tiempo paralelo:   %.6f segundos\n", tiempo_par);

    // Liberar la memoria
    liberar_matriz(A, N1);
    liberar_matriz(B, N2);
    liberar_matriz(C_seq, N1);
    liberar_matriz(C_par, N1);

    return 0;
}
