#ifndef STRINGFUNC_H
#define STRINGFUNC_H

#define MAXWORDLENGTH 60
#define MAXWORDAMOUNT 26072
#define MAXALREADYIN 999

int block1(unsigned char arrayh[],unsigned int a); 

int block2(unsigned char arrayh[],unsigned int a); //маршрут 2/7

int block3(unsigned char arrayh[],unsigned int a); //маршрут 3/3

int block4(unsigned char arrayh[],unsigned int a); //маршрут 4/5

int str_equal(const char *a, const char *b);
#endif