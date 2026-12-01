/* КОДИРОВКА: KOI8-R */
#include <stdio.h>
#include "stringfunc.h"
/*для корректного запуска ./a.out < pushkinKOI-8.txt > KOI-8result.txt*/
int main(void){
    char temp;
    unsigned int amount_of_chars = 0;
    unsigned char charsInput[(MAXWORDAMOUNT*MAXWORDLENGTH)];
    while((temp = getchar()) != EOF) {
        charsInput[amount_of_chars] = (unsigned char)temp;
        amount_of_chars++;
    }
//    getsomewords(charsInput, amount_of_chars);//для проверки
//  printf("\n");
    block1(charsInput, amount_of_chars);
    printf("\n");
    block2(charsInput, amount_of_chars);
    printf("\n");
    block3(charsInput, amount_of_chars);
    printf("\n");
    block4(charsInput, amount_of_chars);
    return 0;
}