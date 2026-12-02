
#include <stdio.h>

#define MAX 10

// Function to read a matrix
void readMatrix(int a[MAX][MAX], int rows, int cols)
{
    int i, j;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            scanf("%d", &a[i][j]);
        }
    }
}

// Function to display a matrix
void displayMatrix(int a[MAX][MAX], int rows, int cols)
{
    int i, j;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            printf("%d\t", a[i][j]);
        }
        printf("\n");
    }
}

// Function for matrix addition
void addMatrices(int a[MAX][MAX], int b[MAX][MAX],
                 int result[MAX][MAX], int rows, int cols)
{
    int i, j;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

// Function for matrix multiplication
void multiplyMatrices(int a[MAX][MAX], int b[MAX][MAX],
                      int result[MAX][MAX],
                      int r1, int c1, int c2)
{
    int i, j, k;

    for (i = 0; i < r1; i++)
    {
        for (j = 0; j < c2; j++)
        {
            result[i][j] = 0;

            for (k = 0; k < c1; k++)
            {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

// Function for matrix transpose
void transposeMatrix(int a[MAX][MAX], int result[MAX][MAX],
                     int rows, int cols)
{
    int i, j;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            result[j][i] = a[i][j];
        }
    }
}

int main()
{
    int A[MAX][MAX], B[MAX][MAX];
    int sum[MAX][MAX], product[MAX][MAX];
    int transpose[MAX][MAX];

    int r1, c1, r2, c2;

    // Read dimensions of first matrix
    printf("Enter rows and columns of Matrix A: ");
    scanf("%d %d", &r1, &c1);

    // Read dimensions of second matrix
    printf("Enter rows and columns of Matrix B: ");
    scanf("%d %d", &r2, &c2);

    // Check valid dimensions
    if (r1 <= 0 || c1 <= 0 || r2 <= 0 || c2 <= 0 ||
        r1 > MAX || c1 > MAX || r2 > MAX || c2 > MAX)
    {
        printf("Invalid matrix dimensions!");
        return 1;
    }

    // Input Matrix A
    printf("Enter elements of Matrix A:\n");
    readMatrix(A, r1, c1);

    // Input Matrix B
    printf("Enter elements of Matrix B:\n");
    readMatrix(B, r2, c2);

    // Matrix Addition
    if (r1 == r2 && c1 == c2)
    {
        addMatrices(A, B, sum, r1, c1);

        printf("\nMatrix Addition:\n");
        displayMatrix(sum, r1, c1);
    }
    else
    {
        printf("\nAddition is not possible.\n");
    }

    // Matrix Multiplication
    if (c1 == r2)
    {
        multiplyMatrices(A, B, product, r1, c1, c2);

        printf("\nMatrix Multiplication:\n");
        displayMatrix(product, r1, c2);
    }
    else
    {
        printf("\nMultiplication is not possible.\n");
    }

    // Transpose of Matrix A
    transposeMatrix(A, transpose, r1, c1);

    printf("\nTranspose of Matrix A:\n");
    displayMatrix(transpose, c1, r1);

    return 0;
}
