#ifndef STRINGFUNC_H
#define STRINGFUNC_H

#define MAXWORDLENGTH 60
#define MAXWORDAMOUNT 26072
#define MAXALREADYIN 999

int getsomewords(char arrayh[],unsigned int a);

int charcounter(char arr[],unsigned int size, char chara); // подсчёт символа в массиве

int block1(char arrayh[],unsigned int a);

int block2(char arrayh[],unsigned int a); //маршрут 2/7

int block3(char arrayh[],unsigned int a); //маршрут 3/3

#endif