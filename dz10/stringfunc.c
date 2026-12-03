#include <stdio.h>
#include "stringfunc.h"

//здесь и далее закомментированные функции означают, что компилятор не может пережить их определение, но неиспользование и сыпет ошибками
//а вариант не предполагает их использования
//static unsigned int str_len(const char *s);
//static void str_copy(char *dest, const unsigned char *src, unsigned int n);
//static int str_chr(const char *s, unsigned char c); //todo поиск первого вхождения или -1
static int is_word_char(unsigned char c);
static int is_lowercase(unsigned char a);
static int is_uppercase(unsigned char a);
static int is_letter(unsigned char c);
static int is_digit(unsigned char c);

/*Задача 1: вывод частот использованных символов*/
int block1(unsigned char arrayh[], unsigned int a) {
    int counts[256] = {0};  /*массив, где индексы - индексы символов по КОИ-8, а значения - количества вхождение этих букв*/

    for (unsigned int i = 0; i < a; i++) {
        counts[arrayh[i]]++;
    }

    for (int i = 0; i < 256; i++) {
        if (counts[i] > 0) {
            unsigned char c = (unsigned char)i;
            if (c == '\n') {
                printf("\\n\t%d\n", counts[i]);
            } else if (c == '\t') {
                printf("\\t\t%d\n", counts[i]);
            } else if (c == '\r') {
                printf("\\r\t%d\n", counts[i]);
            } else if (c == ' ') {
                printf(" \t%d\n", counts[i]);
            } else {
                printf("%c\t%d\n", c, counts[i]);
            }
        }
    }
    return 0;
}

/*Задача 2/7: Вставить восклицательный знак в конце каждой непустой строки текста.*/
int block2(unsigned char arrayh[], unsigned int a){
    unsigned int counter = 0;
    for(unsigned int i = 0; i < a; i++) {
        if(arrayh[i] == '\n'){
            if(counter == 0)
                putchar(arrayh[i]); //пустая строка
            else {
                counter = 0;
                putchar('!'); // непустая строка, добавляем !
                putchar(arrayh[i]);
            }
        }
        else if(arrayh[i] == ' ' || arrayh[i] == '\t' || arrayh[i] == '\r')
            putchar(arrayh[i]); // пробельные символы не делают строку "непустой"
        else{
            counter++;
            putchar(arrayh[i]);
        }
    }
    // если файл закончился без символа '\n', но строка была непустой
    if (counter>0) putchar('1');
    return 0;
}

/*Задача 3/3: Напечатать самое длинное базовое слово в тексте.*/
int block3(unsigned char arrayh[], unsigned int a){
    unsigned char tempword[MAXWORDLENGTH] = {0};
    unsigned char max_word_backwards[MAXWORDLENGTH] = {0};
    unsigned int maxcounter = 0;
    unsigned int counter = 0;

    for (int i = (int)a - 1; i >= -1; i--) {
        if (i >= 0 && is_word_char(arrayh[i])) {
            if (counter < MAXWORDLENGTH) {
                tempword[counter] = arrayh[i];
                counter++;
            }
        } else {
            if (counter >= maxcounter) {
                maxcounter = counter;
                for (unsigned int j = 0; j < maxcounter; j++)
                    max_word_backwards[j] = tempword[j];
            }
            counter = 0;
            for (int j = 0; j < MAXWORDLENGTH; j++) tempword[j] = 0;
        }
    }

    for (int i = (int)maxcounter - 1; i >= 0; i--)
        putchar(max_word_backwards[i]);
    return 0;
}

/*Задача 4/5: Заменить буквы верхнего регистра на нижние и наоборот.*/
int block4(unsigned char arrayh[], unsigned int a){
    unsigned char c;
    for(unsigned int i = 0; i < a; i++) {
        c = arrayh[i];
        if (is_lowercase(c)) {
            if (c == 163) putchar(c + 16);        // ё -> Ё
            else if (c >= 192) putchar(c + 32);   // кириллица
            else putchar(c - 32);                 // латиница
        } else if (is_uppercase(c)) {
            if (c == 179) putchar(c - 16);        // Ё -> ё
            else if (c >= 224) putchar(c - 32);   // кириллица
            else putchar(c + 32);                 // латиница
        } else putchar(c);
    }
    return 0;
}

/* cравнение двух строк: возвращает 1, если строки совпадают побайтово, иначе 0 */
int str_equal(const char *a, const char *b){
    while (*a != '\0' && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

/* static unsigned int str_len(const char *s){
    unsigned int n = 0;
    while (s[n] != '\0')
        n++;
    return n;
}

static void str_copy(char *dest, const unsigned char *src, unsigned int n){
    unsigned int i;
    for (i = 0; i < n; i++)
        dest[i] = (char)src[i];
    dest[i] = '\0';
}
 */
/*проверка является ли буква строчной*/
static int is_lowercase(unsigned char a){
    return ((((a >= 97) && (a <= 122))||((a >= 192) && (a <= 223))) || (a == 163));
}

/*проверка является ли буква заглавной*/
static int is_uppercase(unsigned char a){
    return ((((a >= 65) && (a <= 90))||(a >= 224)) || (a==179));
}

static int is_digit(unsigned char c){
    return c >= '0' && c <= '9';
}

/* Буквами считаются: латиница; кириллица KOI8-R (коды 192..255);
   ё (163) и Ё (179). Украинские и прочие буквы KOI8-R буквами не считаются. */
static int is_letter(unsigned char c){
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
           c >= 192 || c == 179 || c == 163;
}

/* Символ базового слова: буква или цифра */
static int is_word_char(unsigned char c){
    return is_letter(c) || is_digit(c);
}
/* 
static int str_chr(const char *s, unsigned char c){
    int i = 0;
    while (s[i] != '\0') {
        if ((unsigned char)s[i] == c)
            return i;
        i++;
    }
    return -1;
} */