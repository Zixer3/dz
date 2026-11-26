//var 5 9 20 21
#include <wchar.h>
#include "matrixfunc.h"

void print_menu(void){
    wprintf(L"\na\tЗадать размер матрицы (строки, столбцы)\n");
    wprintf(L"b\tЗаполнить матрицу\n");
    wprintf(L"c\tПредставление матрицы (значения, адреса элементов)\n");
    wprintf(L"d\tВычисление среднего арифметического элементов каждой строки матрицы\n");
    wprintf(L"e\tОпределение количества отрицательных элементов матрицы\n");
    wprintf(L"f\tПоиск значения последнего положительного элемента матрицы при обходе по строкам\n");
    wprintf(L"g\tВыход\n");
    wprintf(L"Выберите пункт: ");
}

void matrix_average(int *matptr, unsigned int height, unsigned int lenght) {
    unsigned int try = 0;
    const unsigned int dif = (99 - lenght);

    for (unsigned int i = 0; i < height; i++){
        long long sum = 0; 
        
        for (unsigned int j = 0; j < lenght; j++) {
            sum += *(matptr + i * lenght + (j + (try * dif)));
        }
        try++;
        
        double average = (double)sum / lenght;
        wprintf(L"Строка %u: среднее арифметическое = %.2f\n", i+1, average);
    }
}

void amount_of_negatives(int *matptr, unsigned int height, unsigned int lenght) {
    unsigned int try = 0;
    const unsigned int dif = (99 - lenght);
    unsigned int amount = 0;

    for (unsigned int i = 0; i < height; i++){
        for (unsigned int j = 0; j < lenght; j++) {
            if((*(matptr + i * lenght + (j + (try * dif)))) < 0)
            amount++;
        }
        try++;
        }
        wprintf(L"Количество отрицательных цифр в матрице: %u\n", amount);
}

void last_positive(int *matptr, unsigned int height, unsigned int lenght) {
    unsigned int try = 0;
    const unsigned int dif = (99 - lenght);
    int last = 0;

    for (unsigned int i = 0; i < height; i++){
        for (unsigned int j = 0; j < lenght; j++) {
            if((*(matptr + i * lenght + (j + (try * dif)))) > 0)
            last = *(matptr + i * lenght + (j + (try * dif)));
        }
        try++;
        }
        wprintf(L"Последнее положительное: %d\n", last);
}