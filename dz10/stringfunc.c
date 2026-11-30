#include <stdio.h>
#include "stringfunc.h"

int getsomewords(char arrayh[], unsigned int a){
    for(unsigned int i = 0; i < a; i++) {
        putchar(arrayh[i]);
    }
    return 0;
}
int charcounter(char arr[], unsigned int size, char c) {
    int count = 0;
    for (unsigned int k = 0; k < size; k++) {
        if (arr[k] == c) {
            count++;
        }
    }
    return count;
}

int block1(char arrayh[], unsigned int a){
    int already_in[256][2] = {0}; 
    int counterb = 0;
    int last_already_in = 0;

    for(unsigned int i = 0; i < a; i++){
        counterb = 0;
        
        for(int j = 0; j < last_already_in; j++){
            if((unsigned char)arrayh[i] == (unsigned char)already_in[j][0]) {
                counterb++;
            }
        }

        if (counterb == 0){
            already_in[last_already_in][0] = (unsigned char)arrayh[i];
            already_in[last_already_in][1] = charcounter(arrayh, a, (unsigned char)arrayh[i]);
            last_already_in++;
        }
    }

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
        } else if (c >= 32 && c != 127) {
            printf("%c\t%d\n", c, count);
        } else { //нечитаемые, на всякий случай
            printf("\\x%02X\t%d\n", c, count);
        }
    }

    return 0;
}
/*Задача 2/7: Вставить восклицательный знак в конце каждой непустой строки текста.*/
int block2(char arrayh[], unsigned int a){
    unsigned int counter = 0;
    for(unsigned int i = 0; i < a; i++) {
        if(arrayh[i] == '\n'){
            if(counter == 0)
                putchar(arrayh[i]); //пустая строка
            else {
                counter = 0;
                putchar(33); // непустая строка, добавляем !
                putchar(arrayh[i]);
            }
        }
        else if(arrayh[i] == 32 || arrayh[i] == '\t')
            putchar(arrayh[i]); // пробельные символы не делают строку "непустой"
        else{
            counter++;
            putchar(arrayh[i]);
        }
    }
    // если файл закончился без символа '\n', но строка была непустой
    if (counter>0) putchar(33);
    return 0;
}

int block3(char arrayh[], unsigned int a){
    for(unsigned int i = 0; i < a; i++) {
        putchar(arrayh[i]);
    }
    return 0;
}