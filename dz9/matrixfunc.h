#ifndef MATRIXFUNC_H
#define MATRIXFUNC_H
void print_menu(void);
void matrix_average(int *matptr, unsigned int height, unsigned int lenght);
//20 Определение количества отрицательных элементов матрицы
void amount_of_negatives(int *matptr, unsigned int height, unsigned int lenght);
//<тип_возврата>(<тип_массива> *matptr, size_t rows, size_t cols, ...),
void last_positive(int *matptr, unsigned int height, unsigned int lenght);
#endif