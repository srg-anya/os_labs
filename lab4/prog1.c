#include <stdio.h>
#include "lib.h"

int prime_count(int a, int b);
float e(int x);

int main() {
    char buf[16];
    while (scanf("%15s", buf) == 1) {
        if (buf[0] == '1' && buf[1] == '\0') {
            int a, b;
            if (scanf("%d %d", &a, &b) != 2) {
                fprintf(stderr, "Для команды 1 нужны два целых числа!\n");
                break;
            }
            printf("%d\n", prime_count(a, b));
        } else if (buf[0] == '2' && buf[1] == '\0') {
            int x;
            if (scanf("%d", &x) != 1) {
                fprintf(stderr, "Для команды 2 нужно одно целое число\n");
                break;
            }
            printf("%f\n", e(x));
        } else if (buf[0] == '0' && buf[1] == '\0') {
            fprintf(stderr, "Переключение библиотек доступно только во prog2\n");
        }
    }
    return 0;
}