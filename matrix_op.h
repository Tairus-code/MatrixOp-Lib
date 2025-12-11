/* matrix_op.h */
#ifndef MATRIX_OP_H
#define MATRIX_OP_H

#include <stdio.h>

#define SIZE 3  // 定義矩陣大小固定為 3x3 [cite: 8, 28]

// --- 輔助函式 ---
void print_matrix(int matrix[SIZE][SIZE]);
void print_matrix_double(double matrix[SIZE][SIZE]); // 用於顯示反矩陣(小數)

// --- 基礎運算 [cite: 6] ---
void add_matrix(int a[SIZE][SIZE], int b[SIZE][SIZE], int result[SIZE][SIZE]);
void subtract_matrix(int a[SIZE][SIZE], int b[SIZE][SIZE], int result[SIZE][SIZE]);
void multiply_matrix(int a[SIZE][SIZE], int b[SIZE][SIZE], int result[SIZE][SIZE]);
void element_wise_multiply(int a[SIZE][SIZE], int b[SIZE][SIZE], int result[SIZE][SIZE]);
void transpose_matrix(int a[SIZE][SIZE], int result[SIZE][SIZE]);

// --- 進階運算 [cite: 16] ---
int determinant(int matrix[SIZE][SIZE]);
void adjoint_matrix(int matrix[SIZE][SIZE], int result[SIZE][SIZE]);
void inverse_matrix(int matrix[SIZE][SIZE], double result[SIZE][SIZE]); // 反矩陣結果需為 double

#endif