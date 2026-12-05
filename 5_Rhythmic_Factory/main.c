// --- Day 5: Rhythmic Factory ---
//
// You exit the mountain pass and turn the corner to arrive at some kind of
// large manufacturing facility. Although the facility produces a vast
// assortment of useful components, what you're here for today is multiple
// large tanks of magic smoke.
//
// The Elves don't need any help loading the magic smoke onto the train, so you
// spend a few minutes exploring the interesting machines in the facility. In
// one room, a group of Elves is struggling to operate what appears to be a
// normal microwave.
//
// As you approach, you discover that the Elves are just trying to figure out
// how to input the appropriate cook time for their lunch. Once you're close
// enough to read the button labels, you immediately realize the problem: this
// isn't actually a normal microwave at all. It's a fancy microwave.
//
// Fancy microwaves are similar to normal microwaves. They have a screen which
// can display digits, and they have buttons that let you input the cook time.
// However, one important difference is that fancy microwaves have unusual
// buttons (for optimized product experience ergonomics, apparently).
//
// The screen initially displays the value 0. The available buttons (your
// puzzle input) might be any of the following, where A and B are placeholders
// for numbers:
//
// - [A]: When pressed, appends A to the displayed value. (If the displayed
// value was 0, it is replaced with A instead.) So, if the screen currently
// shows 0, pushing [3] once would change the value to 3, and pushing it a
// second time would change the value to 33.
// - [*A]: When pressed, multiplies the displayed value by A. If the screen
// currently shows 0, pushing [*11] once would leave the value as 0; if the
// screen currently shows 123, pushing [*11] would change the value to 1353.
// - [/A]: When pressed, divides the displayed value by A, rounded down. If the
// screen currently shows 118, pushing [/7] would change the value to 16;
// pushing [/7] again would change the value to 2.
// - [A->B]: When pressed, replaces all instances of A in the displayed value
// with B. If the screen currently shows 101, pushing [1->8] would change the
// value to 808. If the screen currently shows 0, pushing [0->8] would change
// the value to 8.
// - [oct]: When pressed, replaces the displayed value with the digits of its
// octal representation. If the screen currently shows 123, pushing [oct] would
// change the value to 173; pushing [oct] a second time would change the value
// to 255.
// - [bksp]: When pressed, removes the rightmost digit of the displayed value.
// (If the displayed value only had one digit, the value becomes 0 instead.) If
// the screen currently shows 26, pushing [bksp] would change the value to 2;
// pushing [bksp] a second time would change the value to 0, and pushing [bksp]
// again would leave the value as 0.
// - Rather than call you every time they want to cook something in the
// microwave, the Elves would like to know every number that they can reach
// with at most three button presses (starting from the screen displaying 0).
//
// For example, suppose the fancy microwave had these buttons:
//
// [9] [*9] [/2] [1->9] [oct] [bksp]
// Starting from 0, you could obtain the following numbers with at most three
// button presses (where each number is followed by an example method to obtain
// it):
//
// 0: (no buttons pushed)
// 1: [9][oct][bksp]
// 2: [9][/2][/2]
// 4: [9][/2]
// 5: [9][oct][/2]
// 8: [9][*9][bksp]
// 9: [9]
// 11: [9][oct]
// 13: [9][oct][oct]
// 36: [9][/2][*9]
// 40: [9][*9][/2]
// 49: [9][9][/2]
// 81: [9][*9]
// 89: [9][*9][1->9]
// 99: [9][9]
// 119: [9][oct][9]
// 121: [9][*9][oct]
// 143: [9][9][oct]
// 729: [9][*9][*9]
// 819: [9][*9][9]
// 891: [9][9][*9]
// 999: [9][9][9]
//
// The sum of all of these numbers (counting each distinct number only once) is
// 4268.
//
// Considering just the buttons on the Elves' fancy microwave, what is the sum
// of every number reachable in at most three button presses?
//
// --- Part Two ---
//
// Sometimes, when their code is compiling, the Elves have time for more than
// three button presses. They'd like to know every number they can make using
// the buttons on the fancy microwave.
//
// Of course, even fancy microwaves have limits, regardless of what the fancy
// salespeople want you to believe. In this case, the fancy microwave's screen
// can only display at most four digits. As a safety feature, if a button would
// cause the value displayed by the screen to exceed four digits, that button
// instead does nothing.
//
// So, if the displayed value were 4096, pushing [*2] would change the value to
// 8192. However, pushing [*2] while the screen shows 8192 would have no
// effect, leaving the displayed value as 8192.
//
// Consider the above example again. Starting from 0, you could obtain many
// different numbers with any number of button presses. The sum of every
// distinct number you could obtain is 35332647.
//
// What is the sum of every number reachable in any number of button presses?


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <ctype.h>

#include "common.c"
#include "icu.h"

typedef unsigned long long u64;

typedef enum {
    Append,
    Mul,
    Div,
    Replace,
    Octal,
    Bksp,
} command_type;

typedef struct {
    command_type type;
    int num1;
    int num2;
} command_t;

typedef struct {
    command_t items[32];
    size_t size;
} command_list_t;

typedef struct {
    int capacity;
    int size;
    u64 *items;
} numbers_t;

//============================== Part 1 =======================================

// Apply the command to the number and returns the result
u64 command_apply(command_t *cmd, u64 number) {
    char str[32], str2[32];

    switch (cmd->type){
    case Append:
        // Appends a number to the right
        sprintf(str, "%lli", number);
        sprintf(str2, "%i", cmd->num1);
        strcat(str, str2);
        return atoll(str);

    case Mul:
        // Simple enough
        return number * cmd->num1;

    case Div:
        // This is integer division by default, the remainder is stored
        // in another register, so we don't need to round a decimal down
        return number / cmd->num1;

    case Replace:
        // We iterate over the digits and replace them if it applies
        sprintf(str, "%lli", number);
        for (size_t i = 0; i < strlen(str); i++) {
            if (str[i] == ('0' + cmd->num1)) {
                str[i] = '0' + cmd->num2;
            }
        }
        return atoll(str);

    case Octal:
        sprintf(str, "%llo", number);   // Transforms to octal string
        return atoll(str);

    case Bksp:
        if (number < 10) return 0;
        sprintf(str, "%lli", number);
        str[strlen(str) - 1] = '\0'; // Remove last digit
        return atoll(str);
    }

    // Flow should not reach this
    assert(0);
    return 0;
}

// Checks only inside a command delimited by ]
bool str_contains(const char *str, char ch) {
    while (*str != '\0' && *str != ']') {
        if (*str++ == ch) return true;
    }

    return false;
}

command_list_t parse_commands() {
    command_list_t cmd_list = (command_list_t) {
        .size = 0,
    };

    FILE *file = fopen("input", "r");
    assert(file);

    char line[1028];
    cgetline(file, line, 1028);

    command_t cmd;
    char *ptr = line;
    while (true) {
        while (*ptr != '[') {          // Shift to the start of next command
            if (*ptr == '\0') break;   // We reached end of line
            ptr++;
        }
        
        if (*ptr == '\0') break;

        ptr++; // Shift to the content of the command

        if (str_contains(ptr, '>')) {   // Replace
            cmd.type = Replace;
            cmd.num1 = *ptr - '0'; // Get first digit
            ptr += 3;              // Shift to the start of the next number
            cmd.num2 = *ptr - '0'; // Get the second digit
        } else if (isdigit(*ptr)) {     // Append
            cmd.type = Append;
            cmd.num1 = atoi(ptr);
        } else if (*ptr == '*') {       // Multiplication
            cmd.type = Mul;
            cmd.num1 = atoi(ptr + 1);
        } else if (*ptr == '/') {       // Division
            cmd.type = Div;
            cmd.num1 = atoi(ptr + 1);
        } else if (*ptr == 'o') {       // Octal
            cmd.type = Octal;
        } else if (*ptr == 'b') {       // Bksp
            cmd.type = Bksp;
        }

        // Add the parsed command to the list
        cmd_list.items[cmd_list.size++] = cmd;
        ptr++;
    }

    return cmd_list;
}

bool numbers_contains(const numbers_t *numbers, u64 n) {
    for (int i = 0; i < numbers->size; i++) {
        if (numbers->items[i] == n) return true;
    }

    return false;
}

void numbers_set_add(numbers_t *numbers, u64 n) {
    if (n < 10000 && !numbers_contains(numbers, n)) {
        ICU_LIST_ADD(numbers, n);
    }
}

u64 solve_part1(command_list_t *commands) {
    numbers_t numbers;
    ICU_LIST_INIT(&numbers);

    numbers_set_add(&numbers, 0); // Add base case

    // Size 1 sequence numbers
    for (int i = 0; i < (int)commands->size; i++) {
        u64 n = 0;
        n = command_apply(&commands->items[i], n);
        numbers_set_add(&numbers, n);
    }

    // Size 2 sequence numbers
    for (int i = 0; i < (int)commands->size; i++) {
        for (int j = 0; j < (int)commands->size; j++) {
            u64 n = 0;
            n = command_apply(&commands->items[i], n);
            n = command_apply(&commands->items[j], n);
            numbers_set_add(&numbers, n);
        }
    }

    // Size 3 sequence numbers
    for (int i = 0; i < (int)commands->size; i++) {
        for (int j = 0; j < (int)commands->size; j++) {
            for (int k = 0; k < (int)commands->size; k++) {
                u64 n = 0;
                n = command_apply(&commands->items[i], n);
                n = command_apply(&commands->items[j], n);
                n = command_apply(&commands->items[k], n);
                numbers_set_add(&numbers, n);
            }
        }
    }

    // Compute the sum
    u64 n = 0;
    for (int i = 0; i < numbers.size; i++) {
        n += numbers.items[i];
    }

    ICU_LIST_FREE(&numbers);
    return n;
}

//============================== Part 2 =======================================

// We can think of the numbers as representing a graph. The numbers are the
// nodes, and the edges are commands between them. We can guarantee that there
// is no more possible numbers if we explored every possible edge from each
// node. To do this, we use the number list as a kind of queue, in which we
// consume numbers, and for each one we apply all commands to generate the next
// node and insert it in the number list. Since we use the list as both a set
// and a queue, we don't process numbers twice, and is bounded by 9999 as the
// maximum.
u64 solve_part2(command_list_t *commands) {
    numbers_t numbers;
    ICU_LIST_INIT(&numbers);

    // Add first number
    numbers_set_add(&numbers, 0);

    // We process the number list as a queue
    for (int i = 0; i < numbers.size; i++) {
        u64 n = numbers.items[i];

        // Generate next number for each command
        for (int j = 0; j < (int)commands->size; j++) {
            u64 n2 = command_apply(&commands->items[j], n);
            numbers_set_add(&numbers, n2);
        }
    }

    // Compute the sum
    u64 n = 0;
    for (int i = 0; i < numbers.size; i++) {
        n += numbers.items[i];
    }

    return n;
}

//============================== Main =========================================

int main() {
    command_list_t commands = parse_commands();

    // Solve part 1
    u64 solution1 = solve_part1(&commands);
    printf("Part 1 solution: %llu\n", solution1);

    // Solve part 2
    u64 solution2 = solve_part2(&commands);
    printf("Part 2 solution: %llu\n", solution2);

    return 0;
}
