// --- Day 1: Dusty Shed ---
//
// "So, you know how we've been having such bad
// weather?" The Elf's hat is almost blown off her head as she leads you further
// into the outskirts of the North Pole complex. "The planes haven't been able to
// fly for a while, which means we're getting quite low on supplies. If we don't
// get new parts soon, we won't have time to make all the presents for Christmas!"
//
// She leads you around a corner and toward a building you've never been inside.
// "Of course, we haven't always used planes." You almost trip over a long piece
// of metal as she slowly pushes open a rusty door on the side of the building. It
// takes your vision a few moments to adjust to the darkness; at first, all you
// can make out is dust and cobwebs.
//
// "That brings us to our backup plan." You finally manage to resolve the large
// machine in the middle of the room: it's a giant Christmas train! Elves are
// hurriedly cleaning, organizing, loading, and otherwise preparing the train for
// immediate departure.
//
// The Elf carefully leads you through the chaos. "There's an old rail network
// that reaches enough of the important facilities near here to get us what we
// need, if you're quick." Clearly, the Elves have already decided that you will
// be going on this mission.
//
// To save Christmas, the Elves need you to return with the supplies they need by
// December 12th.
//
// Collect stars by solving puzzles. Two puzzles will be made available on each
// day; the second puzzle is unlocked when you complete the first. Each puzzle
// grants one star. Good luck!
//
// There are only six more types of things that the Elves need to find and load on
// the train before it can depart. All of the crates, tanks, boxes, and bins are
// labeled with the ID number of the type of thing they contain; the Elves have
// even found a list of each container's ID number (your puzzle input) for you to
// reference.
//
// Unfortunately, although there was clearly a careful inventory management system
// at work here once, those records seem to have been lost, and so nobody
// remembers what each ID actually means.
//
// You approach a group of Elves searching for the contraptions, gizmos, and
// apparatuses. They have had no luck searching through the hundreds of crates,
// but one of the Elves seems to recall that they used to have a lot of
// apparatuses and gizmos and contraptions.
//
// Maybe there's a faster way to find what they're looking for: identify the
// three most common IDs in the list. For example:
//
// 57
// 57
// 55
// 57
// 76
// 78
// 57
// 45
// 43
// 78
// 43
// 76
// 43
// 78
// 57
// 45
// 57
// 76
// 43
// 43
// 76
//
// In this list, the three most common IDs are 76, 57, and 43. Surely, these are
// the IDs for the gizmos, contraptions, and apparatuses! (Multiplying these IDs
// together gives 186276.)
//
// Analyze your list of IDs. What do you get if you multiply together the three
// IDs which appear most often?
//
// --- Part Two ---
//
// That worked perfectly! The Elves quickly locate all the contraptions,
// apparatuses, and gizmos they need.
//
// While they're loaded onto the train, you go to help the Elves looking for
// the remaining three types of things they need: thingamabobs, thingamajigs,
// and screws. One of the Elves vaguely recalls her grandfather complaining
// about how he had to walk all the way across the shed every time he needed
// a thingamajig, thingamabob, or a screw, since there were always so few
// containers of each.
//
// This time, you'll need to identify the three least common IDs in the list.
// In the example list above, the three least common IDs are 45, 78, and 55;
// these multiply together to produce 193050.
//
// Analyze your list of IDs again. What do you get if you multiply together
// the three IDs which appear least often?


#include <stdio.h>
#include <assert.h>
#include <stdlib.h>

#include "icu.h"
#include "common.c"

#define LINE_SIZE 512

typedef struct {
    int number;
    int count;
} pair_t;

typedef struct {
    size_t capacity;
    size_t size;

    pair_t *items;
} pair_list_t;

void list_add_value(pair_list_t *lst, int value) {
    // Search for the value in the list
    for (size_t i = 0; i < lst->size; i++) {
        if (lst->items[i].number == value) {
            lst->items[i].count++;
            return;
        }
    }

    // If value isn't present, add to the list
    pair_t p = (pair_t) {.number = value, .count = 1};
    ICU_LIST_ADD(lst, p);
}

bool major(int a, int b) {
    return a < b;
}

bool minor(int a, int b) {
    return a > b;
}

int list_get_common(pair_list_t *lst, bool (*cmp)(int a, int b), int *forbidden_nums, size_t forbidden_nums_size) {
    int value       = 0;
    int value_score = -1;
    bool first      = true;

    for (size_t i = 0; i < lst->size; i++) {
        pair_t entry = lst->items[i];

        if (!first && cmp(entry.count, value_score)) continue; // Early continue score

        int n = entry.number;
        bool passed = true;

        // Continue if the number is forbidden
        for (size_t j = 0; j < forbidden_nums_size; j++) {
            if (forbidden_nums[j] == n) passed = false;
        }

        // All checks passed
        if (passed) {
            value       = n;
            value_score = entry.count;
            first       = false;
        }
    }

    return value;
}

void list_get_three_most_common(pair_list_t *lst, int *n0, int *n1, int *n2) {
    int forbidden[2];

    *n0 = list_get_common(lst, major, forbidden, 0);
    forbidden[0] = *n0;

    *n1 = list_get_common(lst, major, forbidden, 1);
    forbidden[1] = *n1;

    *n2 = list_get_common(lst, major, forbidden, 2);
}

void list_get_three_least_common(pair_list_t *lst, int *n0, int *n1, int *n2) {
    int forbidden[2];

    *n0 = list_get_common(lst, minor, forbidden, 0);
    forbidden[0] = *n0;

    *n1 = list_get_common(lst, minor, forbidden, 1);
    forbidden[1] = *n1;

    *n2 = list_get_common(lst, minor, forbidden, 2);
}

int main() {
    char line[LINE_SIZE];
    FILE *f = fopen("input", "r"); assert(f);

    pair_list_t list;
    ICU_LIST_INIT(&list);

    // Parse file
    while (cgetline(f, line, LINE_SIZE) != EOF) {
        int value = atoi(line);
        list_add_value(&list, value);
    }

    int n0, n1, n2;

    // Resolution problem 1
    list_get_three_most_common(&list, &n0, &n1, &n2);
    long solution1 = (long)n0 * n1 * n2;
    printf("problem 1: %li\n", solution1);


    // Resolution problem 2
    list_get_three_least_common(&list, &n0, &n1, &n2);
    long solution2 = (long)n0 * n1 * n2;
    printf("problem 2: %li\n", solution2);

    return 0;
}
