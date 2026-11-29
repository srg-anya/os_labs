#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>
#include "lib.h"


static prime_count_func* prime_count;
static e_func* e;

static int prime_count_stub(int a, int b) {
    (void)a;
    (void)b;
    return 0;
}

static float e_stub(int x) {
    (void)x;
    return 0.0f;
}

static int load_lib(const char *path, void **lib) {
    *lib = dlopen(path, RTLD_LOCAL | RTLD_NOW);
    if (!*lib) {
        fprintf(stderr, "Ошибка загрузки библиотеки\n");
        return 0;
    }

    prime_count = dlsym(*lib, "prime_count");
    e = dlsym(*lib, "e");

    if (!prime_count || !e) {
        fprintf(stderr, "Ошибка поиска символов\n");
        dlclose(*lib);
        *lib = NULL;
        prime_count = prime_count_stub;
        e = e_stub;
        return 0;
    }
    return 1;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "СТрого по примеру: <путь_к_lib1> <путь_к_lib2>\n");
        return EXIT_FAILURE;
    }

    void *lib = NULL;
    int cur = 1;
    const char *lib1 = argv[1];
    const char *lib2 = argv[2];

    if (!load_lib(lib1, &lib)) {
        fprintf(stderr, "Не удалось загрузить lib1\n");
        return EXIT_FAILURE;
    }

    char buf[16];
    while (scanf("%15s", buf) == 1) {
        if (buf[0] == '0' && buf[1] == '\0') {
            dlclose(lib);

            if (cur == 1) {
                cur = 2;
            } else {
                cur = 1;
            }

            const char *path = NULL;
            if (cur == 1) {
                path = lib1;
            } else {
                path = lib2;
            }

            if (!load_lib(path, &lib)) {
                fprintf(stderr, "Не удалось загрузить %s\n", path);
                return EXIT_FAILURE;
            }
            printf("Библиотека переключена на %s\n", path);

        } else if (buf[0] == '1' && buf[1] == '\0') {
            int a, b;
            if (scanf("%d %d", &a, &b) != 2) {
                fprintf(stderr, "Для команды 1 нужны два целых числа\n");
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
        }
    }

    dlclose(lib);
    return 0;
}