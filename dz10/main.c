/* КОДИРОВКА: KOI8-R */
#include <stdio.h>
#include "stringfunc.h"

int main(void){
    char temp;
    unsigned int amount_of_words = 0;
    char charsInput[(MAXWORDAMOUNT*MAXWORDLENGTH)];
    while((temp = getchar()) != EOF) {
        charsInput[amount_of_words] = temp;
        amount_of_words++;
    }
    getsomewords(charsInput, amount_of_words);
    printf("\n");
    block1(charsInput, amount_of_words);
    block2(charsInput, amount_of_words);
    block3(charsInput, amount_of_words);
    return 0;
}