#include <stdio.h>
#define MAX_DIGITS 6 //по условию до 100000
#define MAX_RESULT_DIGITS 20 //примерное

char memory[65536] = {0};
char data[256 * 1024] = {0};
char cpu_model[50] = {0};

void number_to_array(long long N, char array[]);
int is_proper_char(char a);
int array_to_number(char array[]);
void encrypt_number(char array[], char first_letter);
void level1(int N);


int main(void){

    setbuf(stdin, NULL);

    int a;
    int j = 0;

    // считываем модель процессора
    while ((a = getchar()) != '\n' && a != EOF) {
        if (j >= 49) {
            printf("ОШИБКА: слишком большое имя процессора\n");
            return 1;
        }

        cpu_model[j] = a;
        j++;
    }

    if (j == 0) {
        printf("ОШИБКА: модель процессора не может быть пустой\n");
        return 1;
    }

    // считываем число N
    j = 0;
    char array[MAX_DIGITS + 1] = {0};

    while ((a = getchar()) != '\n' && a != EOF) {
        if (!is_proper_char(a)) {
            printf("ОШИБКА: N - число\n");
            return 1;
        }

        if (j >= MAX_DIGITS) {
            printf("ОШИБКА: N - число не больше 100000\n");
            return 1;
        }

        array[j] = a;
        j++;
    }

    if (j == 0) {
        printf("ОШИБКА: N - число, не может быть пустым\n");
        return 1;
    }

    int N = array_to_number(array);

    if (N > 100000) {
        printf("ОШИБКА: N - число не больше 100000\n");
        return 1;
    }

    level1(N);

    return 0;
}


void level1(int N){
    long long sum = 0;
    for(int i = 1; i <= N; i++){
        sum += i;
        memory[i % 65536] = (i % 256);
        data[i % (256 * 1024)] = (sum + i) % 256;
    }
    char result[MAX_RESULT_DIGITS] = {0};

    number_to_array(sum, result);

    // выводим обычную сумму
    for (int i = 0; result[i] != '\0'; i++) {
        putchar(result[i]);
    }
    putchar('\n');

    // шифруем сумму
    encrypt_number(result, cpu_model[0]);

    // выводим зашифрованную сумму
    for (int i = 0; result[i] != '\0'; i++) {
        putchar(result[i]);
    }
    putchar('\n');
}

// вспомогательные функции
int is_proper_char(char a){
    return ((a >= '0') && (a <= '9'));
}

int array_to_number(char array[]){
    int N = 0;
    int counter = 0;
    for(int i = 0; i < MAX_DIGITS; i++){
        if(array[i] == 0) break;
        N = N * 10 + (array[i] - '0');
    }
    return N;
}

void number_to_array(long long N, char array[]){
    int counter = 0;

    if (N == 0) {
        array[0] = '0';
        array[1] = '\0';
        return;
    }

    while (N > 0) {
        array[counter] = (N % 10) + '0';
        N /= 10;
        counter++;
    }

    // переворачиваем массив, так как цифры в обратном порядке
    for (int i = 0; i < counter / 2; i++) {
        char temp = array[i];
        array[i] = array[counter - 1 - i];
        array[counter - 1 - i] = temp;
    }

    array[counter] = '\0';
}

void encrypt_number(char array[], char first_letter){
    int key = first_letter;

    for (int i = 0; array[i] != '\0'; i++) {
        int digit = array[i] - '0';
        array[i] = ((digit + key) % 10) + '0';
    }
}