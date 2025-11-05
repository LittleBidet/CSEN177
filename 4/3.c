#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int N, M, L;
double **matrixA, **matrixB, **matrixC;

//function prototypes
double **initializeMatrix(int r, int c);
void printMatrix(int r, int c, double **matrix);
void *multiplyRow(void* arg);
void freeMatrix(int r, double **matrix);

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s N, M, L\n", argv[0]);
        return 1;
    }

    N = atoi(argv[1]);
    M = atoi(argv[2]);
    L = atoi(argv[3]);
    
    if (N <= 0 || M <= 0 || L <= 0) {
        fprintf(stderr, "Dimensions must be positive\n");
        return 1;
    }

    matrixA = initializeMatrix(N, M);
    matrixB = initializeMatrix(M, L);

    matrixC = initializeMatrix(N, L);

    printf("Matrix A (%d x %d):\n", N, M);
    printMatrix(N, M, matrixA);
    printf("\nMatrix B (%d x %d):\n", M, L);
    printMatrix(M, L, matrixB);

    pthread_t threads[N];
    int i;

    // Create N threads, multiplying one row each
    for (i = 0; i < N; i++) {
        pthread_create(&threads[i], NULL, multiplyRow, (void*)(size_t)i);
    }

    // Wait for all threads to finish
    for (i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
    }
    
    printf("\nResulting Matrix C (%d x %d):\n", N, L);
    printMatrix(N, L, matrixC);
    
    // Free memory
    freeMatrix(N, matrixA);
    freeMatrix(M, matrixB);
    freeMatrix(N, matrixC);

    return 0;
}

double **initializeMatrix(int r, int c) {
    int i, j;
    double **matrix = (double **)malloc(r * sizeof(double *));
    if (matrix == NULL) {
        exit(1);
    }
    for (i = 0; i < r; i++) {
        matrix[i] = (double *)malloc(c * sizeof(double));
        if (matrix[i] == NULL) {
            exit(1);
        }
    }
    
    srand(time(NULL) + r*c);
    for (i = 0; i < r; i++) {
        for (j = 0; j < c; j++) {
            matrix[i][j] = (double)(rand() % 10);
        }
    }
    return matrix;
}

void printMatrix(int r, int c, double **matrix) {
    int i, j;
    for (i = 0; i < r; i++) {
        for (j = 0; j < c; j++) {
            printf("%8.2f", matrix[i][j]);
        }
        printf("\n");
    }
}


void *multiplyRow(void* arg) {
    size_t row = (size_t)arg;
    int j, k;

    for (j = 0; j < L; j++) {
        double temp = 0;
        for (k = 0; k < M; k++) {
            temp += matrixA[row][k] * matrixB[k][j];
        }
        matrixC[row][j] = temp;
    }
    
    pthread_exit(NULL);
}

void freeMatrix(int r, double **matrix) {
    if (matrix == NULL) return;
    for (int i = 0; i < r; i++) {
        free(matrix[i]);
    }
    free(matrix);
}
