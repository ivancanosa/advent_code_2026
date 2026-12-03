// --- Day 3: Foggy Forest ---
//
// The train comes to a stop in a large, misty forest. The Elves are here for
// petrichor, and they need the highest quality petrichor possible. The best
// petrichor comes from natural forests, but the Elves are having trouble
// remembering whether this part of the forest is natural or artificial.
//
// The local afforestation protocols call for trees in artificial forests to be
// somewhat evenly spaced, causing them to sometimes appear in predictable
// arrangements. Even if the forest has been left unattended for a while, these
// predictable arrangements can sometimes still be detected.
//
// That's where you come in. The Elves hand you a map of all of the trees in
// the area (your puzzle input).
//
// The map is a grid where each position either contains a tree (#) or just
// ground (.). Your job is to count the number of times that four trees occur
// exactly at the four corners of a grid-aligned square.
//
// For example, each of these small maps contains one square:
//
// #...#
// .....
// .....
// .....
// #...#
//
// .#..#
// .....
// .....
// .#..#
// .....
//
// .....
// .....
// .##..
// .##..
// .....
//
// #.###
// .##.#
// ##.##
// .#.#.
// .##.#
//
// These maps each contain two squares:
//
// #..#
// .##.
// .##.
// #..#
//
// #...#
// .....
// ..#.#
// .....
// #.#.#
//
// #...#..
// .......
// ..#...#
// .......
// #...#..
// .......
// ..#...#
//
// .##..
// .##.#
// .....
// #.##.
// ..##.
//
// This map contains 5 squares (four small and one large):
//
// #.#.#
// .....
// #.#.#
// .....
// #.#.#
// This map contains 30 squares:
//
// #####
// #####
// #####
// #####
// #####
//
// Analyze your map of all the trees in the area. How many squares does the map
// contain?
//
// --- Part Two ---
//
// As you're finishing your analysis, one of the Elves points out that the
// local afforestation protocols don't actually require that the trees be
// planted in a grid-aligned way. The resulting squares might be rotated!
//
// Your job is once again to count squares, but now, you'll need to include
// squares at any rotation. For example, these maps each contain one square:
//
// #...#
// .....
// .....
// .....
// #...#
//
// .#...
// ....#
// .....
// #....
// ...#.
//
// ..#..
// .....
// #...#
// .....
// ..#..
//
// ....#..
// .......
// #......
// .......
// ......#
// .......
// ..#....
//
// These maps each contain 6 squares (four small squares, a medium square, and
// a large square):
//
// #..#..#
// .......
// .......
// #..#..#
// .......
// .......
// #..#..#
//
// ..#....
// ....#..
// .#....#
// ...#...
// #....#.
// ..#....
// ....#..
//
// This map contains 5 squares:
//
// #.###
// .##.#
// ##.##
// .#.#.
// .##.#
//
// This map contains 196 squares:
//
// #######
// #######
// #######
// #######
// #######
// #######
// #######
//
// Analyze your map again. Allowing for rotated squares, how many squares does
// the map contain?

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "common.c"

#define LINE_SIZE 512

// =========================== Matrix functions ===============================

typedef struct {
    int width;
    int height;
    char *buffer;
} matrix_t;

matrix_t matrix_create(int w, int h) {
    char *b = calloc(w * h, sizeof(char)); assert(b);

    return (matrix_t) {
        .width = w,
        .height = h,
        .buffer = b,
    };
}

bool matrix_is_inbounds(matrix_t *m, int x, int y) {
    return BETWEEN(x, 0, m->width) && BETWEEN(y, 0, m->height);
}

char matrix_get(matrix_t *m, int x, int y) {
    assert(matrix_is_inbounds(m, x, y));

    return m->buffer[x + y * m->width];
}

void matrix_set(matrix_t *m, char value, int x, int y) {
    assert(matrix_is_inbounds(m, x, y));

    m->buffer[x + y * m->width] = value;
}

matrix_t parse_file() {
    FILE *file = fopen("input", "r");
    char line[LINE_SIZE];

    bool first = true;
    matrix_t m;

    int y = 0;

    while (cgetline(file, line, LINE_SIZE) != EOF) {
        if (first) {
            int width = strlen(line);
            m = matrix_create(width, width); // The input matrix is a square
            first = false;                                             
        }

        for (int x = 0; x < m.width; x++) {
            char v = line[x] == '#' ? 1 : 0; // 1 represents a tree, 0 ground
            matrix_set(&m, v, x, y);
        }

        y++;
    }

    fclose(file);

    return m;
}


// =========================== Part 1 =========================================

bool has_tree(matrix_t *m, int x, int y) {
    return matrix_is_inbounds(m, x, y) && matrix_get(m, x, y);
}

int scan_line_from_pivot(matrix_t *m, int x1, int y) {
    int num_squares = 0;

    for (int x2 = x1 + 1; x2 < m->width; x2++) {
        if (matrix_get(m, x2, y)) { // We found a second pivot
            int distance = x2 - x1;
            int y2       = y + distance;

            if (has_tree(m, x1, y2) && has_tree(m, x2, y2)) {
                // We bound a square
                num_squares++;
            }
        }
    }

    return num_squares;
}

int count_squares_part1(matrix_t *m) {
// We will first iterate over all the cells to obtain a pivot tree. Then, scan
// its line to the right to obtain the trees aligned to it, this is the second
// pivot. Then, check that there is also a tree below each pivot at the same
// distance that between them

    int num_squares = 0;

    // Search possible first pivots
    for (int y = 0; y < m->height - 1; y++) {
        for (int x = 0; x < m->width - 1; x++) {
            if (has_tree(m, x, y)) {
                num_squares += scan_line_from_pivot(m, x, y);
            }
        }
    }

    return num_squares;
}


// =========================== Part 2 =========================================

int scan_quarter_circle_from_pivot(matrix_t *m, int x1, int y1) {
    int num_squares = 0;

    // we asign x1 + 1 to x2 to skip trees on top of the first pivot
    for (int x2 = x1 + 1; x2 < m->width; x2++) {
        for (int y2 = y1; y2 >= 0; y2--) {
            int dx = x2 - x1;
            int dy = y1 - y2;

            if (!has_tree(m, x2, y2)) continue; // skip if not tree

            // The first pivot is the bottom left point of the roated square,
            // while The second pivot is the top-left
            if (has_tree(m, x1 + dy, y1 + dx) &&
                has_tree(m, x2 + dy, y2 + dx)) {
                num_squares++;
            }
        }
    }

    return num_squares;
}

int count_squares_part2(matrix_t *m) {
// Instead of scaning a line for each pivot, like in part 1, we scan in a
// quarter of a circle, the upper right one. Then, for each found tree as the
// second pivot, check that there is also other 2 trees in the appropiate
// positions

    int num_squares = 0;

    // Search possible first pivots
    for (int y = 0; y < m->height - 1; y++) {
        for (int x = 0; x < m->width -1; x++) {
            if (has_tree(m, x, y)) {
                num_squares += scan_quarter_circle_from_pivot(m, x, y);
            }
        }
    }

    return num_squares;
}

// =========================== Main ===========================================

int main() {
    matrix_t m = parse_file();

    // Solve part 1
    int solution1 = count_squares_part1(&m);
    printf("Solution 1: %i\n", solution1);

    // Solve part 2
    int solution2 = count_squares_part2(&m);
    printf("Solution 2: %i\n", solution2);

    return 0;
}
