/* matrix_op.c */
#include "matrix_op.h"

// 顯示整數矩陣
void print_matrix(int matrix[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        printf("[ ");
        for(int j = 0; j < SIZE; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("]\n");
    }
    printf("\n");
}

// 顯示浮點數矩陣 (為了反矩陣)
void print_matrix_double(double matrix[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        printf("[ ");
        for(int j = 0; j < SIZE; j++) {
            printf("%.2f ", matrix[i][j]); // 顯示兩位小數
        }
        printf("]\n");
    }
    printf("\n");
}

// 1. 矩陣加法 [cite: 7]
void add_matrix(int a[SIZE][SIZE], int b[SIZE][SIZE], int result[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

// 2. 矩陣減法 [cite: 13]
void subtract_matrix(int a[SIZE][SIZE], int b[SIZE][SIZE], int result[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            result[i][j] = a[i][j] - b[i][j];
        }
    }
}

// 3. 元素對應乘法 (Element-wise Multiplication) [cite: 34, 36]
// 公式：對應位置直接相乘
void element_wise_multiply(int a[SIZE][SIZE], int b[SIZE][SIZE], int result[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            result[i][j] = a[i][j] * b[i][j];
        }
    }
}

// 4. 矩陣乘法 (Matrix Multiplication) [cite: 12, 37]
// 公式：列(Row) 乘 行(Column) 的總和
void multiply_matrix(int a[SIZE][SIZE], int b[SIZE][SIZE], int result[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            result[i][j] = 0; // 初始化
            for(int k = 0; k < SIZE; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

// 5. 轉置矩陣 (Transpose) [cite: 14, 38]
// 公式：行變列，列變行
void transpose_matrix(int a[SIZE][SIZE], int result[SIZE][SIZE]) {
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            result[j][i] = a[i][j]; // 注意這裡索引互換
        }
    }
}

// 6. 行列式 (Determinant) [cite: 17, 45]
// 公式展開：a11(a22a33-a23a32) - a12(a21a33-a23a31) + a13(a21a32-a22a31)
int determinant(int m[SIZE][SIZE]) {
    int det = m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) -
              m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
              m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
    return det;
}

// 7. 伴隨矩陣 (Adjoint Matrix) [cite: 18, 51]
// 這是最複雜的部分。步驟：先算餘因子(Cofactor)，再轉置(Transpose)。
// 為了程式碼簡潔，我們可以直接計算 "轉置後位置的餘因子"。
// Result[i][j] 存放的是 Input[j][i] 的餘因子。
void adjoint_matrix(int m[SIZE][SIZE], int result[SIZE][SIZE]) {
    // 根據作業公式 ，我們計算每個位置的 2x2 子行列式
    // 注意正負號 checkerboard pattern: + - + / - + - / + - +
    
    // 第一列 (原本是算 m[0][x] 的餘因子，因為轉置所以放在 result[x][0])
    result[0][0] = +(m[1][1] * m[2][2] - m[1][2] * m[2][1]);
    result[1][0] = -(m[1][0] * m[2][2] - m[1][2] * m[2][0]);
    result[2][0] = +(m[1][0] * m[2][1] - m[1][1] * m[2][0]);

    // 第二列 (原本是算 m[1][x] 的餘因子，放在 result[x][1])
    result[0][1] = -(m[0][1] * m[2][2] - m[0][2] * m[2][1]);
    result[1][1] = +(m[0][0] * m[2][2] - m[0][2] * m[2][0]);
    result[2][1] = -(m[0][0] * m[2][1] - m[0][1] * m[2][0]);

    // 第三列 (原本是算 m[2][x] 的餘因子，放在 result[x][2])
    result[0][2] = +(m[0][1] * m[1][2] - m[0][2] * m[1][1]);
    result[1][2] = -(m[0][0] * m[1][2] - m[0][2] * m[1][0]);
    result[2][2] = +(m[0][0] * m[1][1] - m[0][1] * m[1][0]);
}

// 8. 反矩陣 (Inverse Matrix) [cite: 20, 66]
// 公式：(1 / Det) * Adjoint
void inverse_matrix(int m[SIZE][SIZE], double result[SIZE][SIZE]) {
    int det = determinant(m);
    
    if (det == 0) {
        printf("Error: Matrix is singular (Determinant is 0), no inverse.\n");
        return;
    }

    int adj[SIZE][SIZE];
    adjoint_matrix(m, adj); // 先取得伴隨矩陣

    // 將伴隨矩陣的每個元素除以行列式
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            result[i][j] = (double)adj[i][j] / det;
        }
    }
}

/* main.c */
#include <stdio.h>
#include "matrix_op.h"

int main() {
    // 定義兩個測試矩陣
    int A[SIZE][SIZE];
    printf("Enter elements of Matrix A (3x3):\n");
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            printf("A[%d][%d]: ", i, j);
            scanf("%d", &A[i][j]);
        }
    }
    
    int B[SIZE][SIZE];
    printf("Enter elements of Matrix B (3x3):\n");
    for(int i = 0; i < SIZE; i++) {
        for(int j = 0; j < SIZE; j++) {
            printf("B[%d][%d]: ", i, j);
            scanf("%d", &B[i][j]);
        }
    }

    int result_int[SIZE][SIZE];
    double result_double[SIZE][SIZE];

    printf("=== Matrix A ===\n");
    print_matrix(A);
    printf("=== Matrix B ===\n");
    print_matrix(B);

    // 1. 加法
    printf("--- Addition (A + B) ---\n");
    add_matrix(A, B, result_int);
    print_matrix(result_int);

    // 2. 減法
    printf("--- Subtraction (A - B) ---\n");
    subtract_matrix(A, B, result_int);
    print_matrix(result_int);

    // 3. 矩陣乘法
    printf("--- Matrix Multiplication (A * B) ---\n");
    multiply_matrix(A, B, result_int);
    print_matrix(result_int);
    
    // 4. 元素對應乘法
    printf("--- Element-wise Multiplication (A . B) ---\n");
    element_wise_multiply(A, B, result_int);
    print_matrix(result_int);

    // 5. 轉置
    printf("--- Transpose of A ---\n");
    transpose_matrix(A, result_int);
    print_matrix(result_int);

    // 6. 行列式
    printf("--- Determinant of A ---\n");
    int det = determinant(A);
    printf("Det(A) = %d\n\n", det);

    // 7. 伴隨矩陣
    printf("--- Adjoint of A ---\n");
    adjoint_matrix(A, result_int);
    print_matrix(result_int);

    // 8. 反矩陣
    printf("--- Inverse of A ---\n");
    inverse_matrix(A, result_double);
    print_matrix_double(result_double);

    return 0;
}