// Simple C Build
#pragma once
#pragma GCC system_header

#define _XOPEN_SOURCE 500
#define __USE_XOPEN_EXTENDED

#include <stddef.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdarg.h>

#define ICU_ARRAY_SIZE(arr) ( sizeof(arr) / sizeof(arr[0]) )
#define ICU_STR_SIZE 1024
#define ICU_LIST_INIT_CAPACITY 8

#define ICU_LIST_INIT(lst) do { \
    (lst)->capacity = ICU_LIST_INIT_CAPACITY; \
    (lst)->size     = 0; \
    (lst)->items    = malloc(sizeof(*(lst)->items) * (lst)->capacity); \
    assert((lst)->items);} while(0);

#define ICU_LIST_ADD(lst, value) do { \
    if ((lst)->size >= (lst)->capacity) { \
        (lst)->capacity *= 2; \
        (lst)->items     = realloc((lst)->items, sizeof(*(lst)->items) * (lst)->capacity); \
        assert((lst)->items); \
    } \
    (lst)->items[(lst)->size++] = value; } while(0);

#define ICU_LIST_FREE(lst) do { \
    free((lst)->items); \
    (lst)->capacity = 0; \
    (lst)->size     = 0; } while(0);

#define ICU_LIST_CLEAN(lst) do { \
    (lst)->size = 0;} while(0);

#define ICU_LIST_REMOVE(lst, pos) do { \
    assert((pos) >= 0 && (pos) < (lst)->size); \
    for (int i = (pos); i < (lst)->size - 1; i++) { \
        (lst)->items[i] = (lst)->items[i + 1]; \
    } \
    (lst)->size--;} while(0);


typedef struct {
    size_t capacity;
    size_t size;
    char **items;
} icu_str_list;

// ======== File operations ====

#include <sys/stat.h>
#include <ftw.h>
#include <unistd.h>

bool icu_file_exists(const char *file) {
    struct stat _;
    return stat(file, &_) != -1;
}

int icu_should_recompile(const char *foutput, const char *finput) {
    struct stat input_stat, output_stat;

    if (stat(foutput, &output_stat) == -1) {
        return 1;
    }

    if (stat(finput, &input_stat) == -1) {
        fprintf(stderr, "File %s stat error", finput);
        exit(1);
    }

    return input_stat.st_mtime > output_stat.st_mtime;
}

int icu_mkdir(const char *dir) {
    struct stat dir_stat;
    if (!icu_file_exists(dir)) {
        mkdir(dir, 0700);
    }
}

int unlink_cb(const char *fpath, const struct stat *sb, int typeflag, struct FTW *ftwbuf) {
    int rv = remove(fpath);

    if (rv) {
        perror(fpath);
    }

    return rv;
}

int icu_rm(const char *path) {
    return nftw(path, unlink_cb, 64, FTW_DEPTH | FTW_PHYS);
}

// ======== Cmd =========

int exec_command(const char *command) {
    printf("%s\n", command);
    fflush(stdout);
    return system(command);
}

void str_add(char *dst, const char ch) {
    while (*dst != '\0') dst++;
    *dst++ = ch;
    *dst   = '\0';
}

void str_append(char *dst, const char *src) {
    str_add(dst, ' ');
    strcat(dst, src);
}

typedef struct {
    icu_str_list args;
} icu_cmd_t;

icu_cmd_t icu_cmd_create() {
    icu_str_list args;
    ICU_LIST_INIT(&args);

    return (icu_cmd_t) {
        .args = args,
    };
}

void icu_cmd_add_arr(icu_cmd_t *cmd, size_t n, const char *arr[]) {
    for (int i = 0; i < n; i++) {
        char *str = strdup(arr[i]);
        assert(str);
        ICU_LIST_ADD(&cmd->args, str);
    }
}

#define icu_cmd_add(cmd, ...) \
        icu_cmd_add_arr(cmd,\
            sizeof((const char*[]){__VA_ARGS__}) / sizeof(const char *), \
            (const char *[]){__VA_ARGS__})

void icu_cmd_clear(icu_cmd_t *cmd) {
    for (int i = 0; i < cmd->args.size; i++) {
        free(cmd->args.items[i]);
    }
    ICU_LIST_CLEAN(&cmd->args);
}

void icu_cmd_pop(icu_cmd_t *cmd) {
    assert(cmd->args.size > 0);
    ICU_LIST_REMOVE(&cmd->args, cmd->args.size - 1);
}

void icu_cmd_pop_n(icu_cmd_t *cmd, int n) {
    for (int i = 0; i < n; i++) {
        icu_cmd_pop(cmd);
    }
}

void icu_cmd_free(icu_cmd_t *cmd) {
    for (int i = 0; i < cmd->args.size; i++) {
        free(cmd->args.items[i]);
    }
    ICU_LIST_FREE(&cmd->args);
}

char* icu_cmd_to_string(const icu_cmd_t *cmd) {
    size_t len = 0;
    for (int i = 0; i < cmd->args.size; i++) {
        len += 1;
        len += strlen(cmd->args.items[i]);
    }

    char *command = calloc(len, sizeof(char));
    assert(command);
    command[0] = '\0';
    
    for (int i = 0; i < cmd->args.size; i++) {
        strcat(command, cmd->args.items[i]);
        strcat(command, " ");
    }

    return command;
}

void icu_cmd_print(const icu_cmd_t *cmd) {
    for (int i = 0; i < cmd->args.size; i++) {
        printf(i == cmd->args.size - 1 ? "%s" : "%s ",
                cmd->args.items[i]);
    }
    printf("\n");
}

int icu_cmd_execute(const icu_cmd_t *cmd) {
    char *str = icu_cmd_to_string(cmd);
    printf("%s\n", str);
    fflush(stdout);

    int r = system(str);
    free(str);
    return r;
}

// ============ Utilities ===========

#ifdef __linux__
const char *recompile_command = "cc icu.c -o icu";
#elif _WIN32
const char *recompile_command = "cl icu.c";
#endif

void icu_selfcompile(int argc, char *argv[]) {
    const char *no_selfcompile_flag = "--icu-no-selfcompile";

    // Early return no selfcompile
    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], no_selfcompile_flag) == 0) {
            return;
        }
    }

    // TODO copy here the first compilation command
    int r = system(recompile_command);
    if (r != 0) exit(r);                                       

    // Execute builder again
    char command[ICU_STR_SIZE] = {0};
    for (int i = 0; i < argc; i++) {
        str_append(command, argv[i]);
    }
    str_append(command, no_selfcompile_flag);
    exit(system(command));
}
