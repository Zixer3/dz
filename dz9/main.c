#include "matrixfunc.h"
#include <locale.h>
#include <wchar.h>


/*
a Задать размер матрицы (строки, столбцы)
b Заполнить матрицу
c Представление матрицы (значения, адреса элементов)
d [Функция 1] \
e [Функция 2] > (название вашей функции)
f [Функция 3] /
g Выход
Выберите пункт: _*/

int main(void){
    int choice;
    int matrix[99][99] = {0};
    short int matrixgotchanges1 = 0;
    short int matrixgotchanges2 = 0;
    int subchoice;
    unsigned int height = 0; //кол-во строк
    unsigned int lenght = 0; //кол-во столбцов

    wint_t stopper = 'g';
    setlocale(LC_ALL, "");
    print_menu();
    while(((choice = getwchar()) != WEOF) && (choice != stopper)){
        switch(choice){
            case L'a':{
                getwchar();
                wprintf(L"Выберите, что вы хотите изменить: [1]Строки или [2]Столбцы?\n");
                while(subchoice = getwchar()){
                    switch(subchoice){
                        case L'1':
                            wprintf(L"Введите количество строк: ");
                            wscanf(L"%u", &height);
                            if(height > 0)
                            wprintf(L"Нынешнее количество строк: %u\n", height);
                            else
                            wprintf(L"Количество строк осталось неизменным, введите положительное значение.\n");
                            
                            print_menu();
                            continue;
                        case L'2':
                            wprintf(L"Введите количество столбцов: ");
                            wscanf(L"%u", &lenght);
                            if(lenght > 0)
                            wprintf(L"Нынешнее количество столбцов: %u\n", lenght);
                            else
                            wprintf(L"Количество столбцов осталось неизменным, введите положительное значение.\n");
                            
                            print_menu();
                            continue;
                        case L'\n':
                            break;
                        default: wprintf(L"Некорректный ввод, выход в главное меню\n"); print_menu(); break;
                        
                    }
                    break;
                }
                continue;
            }
            case L'b':{
                if((height != 0) && (lenght != 0)){
                    wprintf(L"Вводите каждые значения\n");
                    for(unsigned int i = 0; i<height; i++){
                        wprintf(L"Строка %u:\n", i+1);
                        for(unsigned int j = 0; j < lenght; j++){
                            wscanf(L"%d", &matrix[i][j]);
                        }
                    }
                }
                else wprintf(L"Вы предварительно не ввели количество стобцов или строк!\n");

                print_menu();
                break;
            }

            case L'c':{
                if((height != 0) && (lenght != 0)){
                    wprintf(L"Матрица:\n");
                    for(unsigned int i = 0; i<height; i++){
                        for(unsigned int j = 0; j < lenght; j++){
                            wprintf(L"%d\t",  matrix[i][j]);
                        }
                        wprintf(L"\n");
                    }

                    wprintf(L"Адреса:\n");
                    for(unsigned int i = 0; i<height; i++){
                        for(unsigned int j = 0; j < lenght; j++){
                            wprintf(L"%d ",  &matrix[i][j]);
                        }
                        wprintf(L"\n");
                    }
                }
                else wprintf(L"Вы предварительно не ввели количество стобцов или строк!\n");

                print_menu();
                break;
            }

            case L'd':{
                if((height != 0) && (lenght != 0)){
                    matrix_average(&matrix[0][0], height, lenght);
                }
                else wprintf(L"Вы предварительно не ввели количество стобцов или строк!\n");

                print_menu();
                break;
            }

            case L'e':{
                if((height != 0) && (lenght != 0)){
                    amount_of_negatives(&matrix[0][0], height, lenght);
                }
                else wprintf(L"Вы предварительно не ввели количество стобцов или строк!\n");

                print_menu();
                break;
            }

            case L'f':{
                if((height != 0) && (lenght != 0)){
                    last_positive(&matrix[0][0], height, lenght);
                }
                else wprintf(L"Вы предварительно не ввели количество стобцов или строк!\n");

                print_menu();
                break;
            }

            case L'\n': continue;
            default:
            wprintf(L"Некорректный ввод\n");
            print_menu();
        }



        
    }

    return 0;
}