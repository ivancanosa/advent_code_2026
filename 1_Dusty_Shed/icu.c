#include "../icu.h"

int main(int argc, char *argv[]) {
    icu_selfcompile(argc, argv);

    icu_cmd_t cmd = icu_cmd_create();

    icu_cmd_add(&cmd, "cc -I../ -g -Wall -Wextra main.c -o main");

    int r = icu_cmd_execute(&cmd);
    return r;
}
