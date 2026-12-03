#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define SIZE 3

//here are the shared matrices
int A[SIZE][SIZE];
int B[SIZE][SIZE];
int C[SIZE][SIZE];

// Function executed by each child thread
void *multiply_row(void *arg)
{
    int row = *(int *)arg;

    // Calculate each column in the assigned row
    for (int j = 0; j < SIZE; j++)
    {
        C[row][j] = 0;

        for (int k = 0; k < SIZE; k++)
        {
            C[row][j] += A[row][k] * B[k][j];
        }
    }

    pthread_exit(NULL);
}

// Function to print a matrix
void printMatrix(int matrix[SIZE][SIZE])
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            printf("%d ", matrix[i][j]);
        }

        printf("\n");
    }
}

int main()
{
    pthread_t threads[SIZE];

    // Each thread receives its own row number
    int rows[SIZE] = {0, 1, 2};

    // Read matrix A
    printf("Enter the elements of matrix A (3x3):\n");

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            printf("A[%d][%d]: ", i, j);
            scanf("%d", &A[i][j]);
        }
    }

    // Read matrix B
    printf("\nEnter the elements of matrix B (3x3):\n");

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            printf("B[%d][%d]: ", i, j);
            scanf("%d", &B[i][j]);
        }
    }

    // Create three child threads
    for (int i = 0; i < SIZE; i++)
    {
        pthread_create(&threads[i], NULL,
                       multiply_row, &rows[i]);
    }

    // Wait for all three threads
    for (int i = 0; i < SIZE; i++)
    {
        pthread_join(threads[i], NULL);
    }

    // Parent prints the matrices and result
    printf("\nMatrix A:\n");
    printMatrix(A);

    printf("\nMatrix B:\n");
    printMatrix(B);

    printf("\nResult of matrix multiplication:\n");
    printMatrix(C);

    return 0;
}


