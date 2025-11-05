#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Global variables for matrices and dimensions
int N, M, L;
double **matrixA, **matrixB, **matrixC;

struct thread_args {
    int row;
    int col;
};

// Function prototypes
double **allocateMatrix(int r, int c);
double **initializeMatrix(int r, int c);
void printMatrix(int r, int c, double **matrix);
void *multiplyElement(void* arg);
void freeMatrix(int r, double **matrix);

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s N M L\n", argv[0]);
        return 1;
    }

    N = atoi(argv[1]);
    M = atoi(argv[2]);
    L = atoi(argv[3]);
    
    if (N <= 0 || M <= 0 || L <= 0) {
        fprintf(stderr, "Dimensions must be positive\n");
        return 1;
    }

    // Initialize matrices A and B with random values
    matrixA = initializeMatrix(N, M);
    matrixB = initializeMatrix(M, L);

    // Only allocate matrix C, no need to initialize with random data
    matrixC = allocateMatrix(N, L);

    printf("Matrix A (%d x %d):\n", N, M);
    printMatrix(N, M, matrixA);
    printf("\nMatrix B (%d x %d):\n", M, L);
    printMatrix(M, L, matrixB);

    // Creates N * L threads
    pthread_t threads[N * L];
    int i, j;
    int thread_count = 0;

    for (i = 0; i < N; i++) {
        for (j = 0; j < L; j++) {
            struct thread_args *args = (struct thread_args *)malloc(sizeof(struct thread_args));
            if (args == NULL) {
                perror("Failed to allocate thread args");
                exit(1);
            }
            args->row = i;
            args->col = j;
            
            if (pthread_create(&threads[thread_count], NULL, multiplyElement, (void*)args) != 0) {
                perror("Failed to create thread");
                exit(1);
            }
            thread_count++;
        }
    }

    // Wait for all N * L threads to finish
    for (i = 0; i < (N * L); i++) {
        pthread_join(threads[i], NULL);
    }
    
    printf("\nResulting Matrix C (%d x %d):\n", N, L);
    printMatrix(N, L, matrixC);
    
    // Frees memory
    freeMatrix(N, matrixA);
    freeMatrix(M, matrixB);
    freeMatrix(N, matrixC);

    return 0;
}

// Allocates memory for a r x c matrix
double **allocateMatrix(int r, int c) {
    int i;
    double **matrix = (double **)malloc(r * sizeof(double *));
    if (matrix == NULL) {
        perror("Failed to allocate matrix rows");
        exit(1);
    }
    for (i = 0; i < r; i++) {
        matrix[i] = (double *)malloc(c * sizeof(double));
        if (matrix[i] == NULL) {
            perror("Failed to allocate matrix columns");
            exit(1);
        }
    }
    return matrix;
}

// Initializes matrix with random values
double **initializeMatrix(int r, int c) {
    double **matrix = allocateMatrix(r, c);
    
    srand(time(NULL) + r*c);
    int i, j;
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


void *multiplyElement(void* arg) {
    struct thread_args *args = (struct thread_args *)arg;
    int row = args->row;
    int col = args->col;
    
    int k;
    double temp = 0;

    // Dot Product
    for (k = 0; k < M; k++) {
        temp += matrixA[row][k] * matrixB[k][col];
    }
    
    matrixC[row][col] = temp;

    free(args);
    
    pthread_exit(NULL);
}

// Frees all memory associates with the matrix
void freeMatrix(int r, double **matrix) {
    if (matrix == NULL) return;
    for (int i = 0; i < r; i++) {
        free(matrix[i]);
    }
    free(matrix);
}