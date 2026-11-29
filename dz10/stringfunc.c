#include <stdio.h>
#include "stringfunc.h"

int getsomewords(char arrayh[], unsigned int a){
    for(unsigned int i = 0; i < a; i++) {
        putchar(arrayh[i]);
    }
    return 0;
}

int charcounter(char arrayh[], char chara){
    unsigned int counter = 0;
    for(int i = 0; i < (MAXWORDLENGTH*MAXWORDAMOUNT); i++){
        if (arrayh[i] == chara)
            counter++;
    }
    return counter;
}

int block1(char arrayh[], unsigned int a){
     // 1. ОБНУЛЯЕМ МАССИВ, ЧТОБ НЕ БЫЛО МУСОРА
    int already_in[MAXALREADYIN][2] = {0}; 
    int counterb = 0;
    int last_already_in = 0;

    for(unsigned int i = 0; i < a; i++){
        counterb = 0; // Сбрасываем счётчик для каждого нового символа
        
        // 2. ПРОВЕРЯЕМ ТОЛЬКО ЗАПОЛНЕННЫЕ ЯЧЕЙКИ, а не весь массив до потолка
        for(int j = 0; j < last_already_in; j++){
            // Приводим к unsigned char, иначе русские буквы в UTF-8 сломают сравнение
            if((unsigned char)arrayh[i] == (unsigned char)already_in[j][0]) {
                counterb++;
            }
        }

        if (counterb == 0){
            // Символ новый, записываем его
            already_in[last_already_in][0] = (unsigned char)arrayh[i];
            
            // Вызываем твою функцию подсчёта (или считай прямо здесь циклом, это в 100 раз быстрее)
            already_in[last_already_in][1] = charcounter(arrayh, arrayh[i]); 
            last_already_in++;
        }
    }
    printf("\n");
    // 3. ПРАВИЛЬНЫЙ ВЫВОД (чтоб не было "пустых символов" и методичка была довольна)
    for(int i = 0; i < last_already_in; i++){
        unsigned char c = (unsigned char)already_in[i][0];
        int count = already_in[i][1];

        if (c == '\n') {
            printf("\\n\t%d\n", count);
        } else if (c == '\t') {
            printf("\\t\t%d\n", count);
        } else if (c == '\r') {
            printf("\\r\t%d\n", count);
        } else if (c == ' ') {
            printf(" \t%d\n", count);
        } else if (c >= 32 && c <= 126) {
            // Печатаемые ASCII символы (буквы, цифры, знаки препинания)
            printf("%c\t%d\n", c, count);
        } else {
            // Все остальные байты (включая UTF-8) выводим как код
            printf("\\x%02X\t%d\n", c, count); //todo нихуя не робит
        }
    }
}

