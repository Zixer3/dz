/* ENCODING: KOI8-R */
#include <stdio.h>
#include "stringfunc.h"

/* Запуск: ./main <маршрут> < pushkinKOI-8.txt > result.txt
   Маршруты варианта: 1, 2/7, 3/3, 4/5 */
int main(int argc, char *argv[]){
    int route = 0;
    int temp;
    unsigned int amount_of_chars = 0;
    static unsigned char charsInput[MAXWORDAMOUNT * MAXWORDLENGTH];

    /* Разбор аргументов до чтения входа */
    if (argc < 2) {
        fprintf(stderr, "Используйте: ./main <маршрут> [параметр] < input > output\n");
        return 2;
    }
    if (argc > 2) {   // ни один маршрут варианта не принимает параметр 
        fprintf(stderr, "Маршрут %s не принимает параметр\n", argv[1]);
        return 2;
    }

    if (str_equal(argv[1], "1"))        route = 1;
    else if (str_equal(argv[1], "2/7")) route = 2;
    else if (str_equal(argv[1], "3/3")) route = 3;
    else if (str_equal(argv[1], "4/5")) route = 4;
    else {
        fprintf(stderr, "Маршрут %s не входит в вариант\n", argv[1]);
        return 4;
    }

    while ((temp = getchar()) != EOF) {
        if (amount_of_chars >= sizeof(charsInput)) {
            fprintf(stderr, "Входной текст слишком большой\n");
            return 1;
        }
        charsInput[amount_of_chars] = (unsigned char)temp;
        amount_of_chars++;
    }
    if (ferror(stdin)) {
        fprintf(stderr, "Ошибка чтения входных данных\n");
        return 1;
    }

    /* Вызов выбранной задачи */
    switch (route) {
        case 1: block1(charsInput, amount_of_chars); break;
        case 2: block2(charsInput, amount_of_chars); break;
        case 3: block3(charsInput, amount_of_chars); break;
        case 4: block4(charsInput, amount_of_chars); break;
    }
    return 0;
}