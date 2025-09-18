#include <stdio.h>
#include <stdlib.h>
int** allocate_matrix(int n) {
    int **M = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++)
        M[i] = (int*)calloc(n, sizeof(int)); 
    return M;
}
void free_matrix(int **M, int n) {
    for (int i = 0; i < n; i++)
        free(M[i]);
    free(M);
}
void add_matrix(int **A, int **B, int **C, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] + B[i][j];
}
void sub_matrix(int **A, int **B, int **C, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            C[i][j] = A[i][j] - B[i][j];
}
void strassen(int **A, int **B, int **C, int n) {
    if (n == 1) { 
        C[0][0] = A[0][0] * B[0][0];
        return;
    }
    int k = n / 2;
    int **A11 = allocate_matrix(k);
    int **A12 = allocate_matrix(k);
    int **A21 = allocate_matrix(k);
    int **A22 = allocate_matrix(k);

    int **B11 = allocate_matrix(k);
    int **B12 = allocate_matrix(k);
    int **B21 = allocate_matrix(k);
    int **B22 = allocate_matrix(k);
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + k];
            A21[i][j] = A[i + k][j];
            A22[i][j] = A[i + k][j + k];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + k];
            B21[i][j] = B[i + k][j];
            B22[i][j] = B[i + k][j + k];
        }
    }
    int **M1 = allocate_matrix(k);
    int **M2 = allocate_matrix(k);
    int **M3 = allocate_matrix(k);
    int **M4 = allocate_matrix(k);
    int **M5 = allocate_matrix(k);
    int **M6 = allocate_matrix(k);
    int **M7 = allocate_matrix(k);

    int **temp1 = allocate_matrix(k);
    int **temp2 = allocate_matrix(k);
    add_matrix(A11, A22, temp1, k);
    add_matrix(B11, B22, temp2, k);
    strassen(temp1, temp2, M1, k);
    add_matrix(A21, A22, temp1, k);
    strassen(temp1, B11, M2, k);
    sub_matrix(B12, B22, temp2, k);
    strassen(A11, temp2, M3, k);
    sub_matrix(B21, B11, temp2, k);
    strassen(A22, temp2, M4, k);
    add_matrix(A11, A12, temp1, k);
    strassen(temp1, B22, M5, k);
    sub_matrix(A21, A11, temp1, k);
    add_matrix(B11, B12, temp2, k);
    strassen(temp1, temp2, M6, k);
    sub_matrix(A12, A22, temp1, k);
    add_matrix(B21, B22, temp2, k);
    strassen(temp1, temp2, M7, k);
    int **C11 = allocate_matrix(k);
    int **C12 = allocate_matrix(k);
    int **C21 = allocate_matrix(k);
    int **C22 = allocate_matrix(k);
    add_matrix(M1, M4, temp1, k);
    sub_matrix(temp1, M5, temp2, k);
    add_matrix(temp2, M7, C11, k);
    add_matrix(M3, M5, C12, k);
    add_matrix(M2, M4, C21, k);
    sub_matrix(M1, M2, temp1, k);
    add_matrix(temp1, M3, temp2, k);
    add_matrix(temp2, M6, C22, k);
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < k; j++) {
            C[i][j] = C11[i][j];
            C[i][j + k] = C12[i][j];
            C[i + k][j] = C21[i][j];
            C[i + k][j + k] = C22[i][j];
        }
    }
    free_matrix(A11, k); 
    free_matrix(A12, k);
    free_matrix(A21, k);
    free_matrix(A22, k);
    free_matrix(B11, k); 
    free_matrix(B12, k); 
    free_matrix(B21, k); 
    free_matrix(B22, k);
    free_matrix(M1, k); 
    free_matrix(M2, k); 
    free_matrix(M3, k); 
    free_matrix(M4, k);
    free_matrix(M5, k); 
    free_matrix(M6, k); 
    free_matrix(M7, k);
    free_matrix(C11, k); 
    free_matrix(C12, k); 
    free_matrix(C21, k); 
    free_matrix(C22, k);
    free_matrix(temp1, k); 
    free_matrix(temp2, k);
}
void print_matrix(int **M, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", M[i][j]);
        printf("\n");
    }
}
int next_power_of_two(int n) {
    int p = 1;
    while (p < n) p *= 2;
    return p;
}

int main() {
    int n;
    printf("Enter size of matrix (n x n): ");
    scanf("%d", &n);

    int newSize = next_power_of_two(n);

    int **A = allocate_matrix(newSize);
    int **B = allocate_matrix(newSize);
    int **C = allocate_matrix(newSize);

    printf("Enter matrix A:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &A[i][j]);

    printf("Enter matrix B:\n");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &B[i][j]);

    strassen(A, B, C, newSize);

    printf("Resultant matrix:\n");
    for (int i = 0; i < n; i++) { 
        for (int j = 0; j < n; j++)
            printf("%d ", C[i][j]);
        printf("\n");
    }

    free_matrix(A, newSize);
    free_matrix(B, newSize);
    free_matrix(C, newSize);

    return 0;
}
