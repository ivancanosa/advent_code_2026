// --- Day 4: Perilous Pier ---
//
// The ever-growing train slowly rolls to a stop near an array of shipping
// containers at the top secret North Pole port. Although these containers
// surely hold many useful things, the Elves are specifically looking for a
// shipment of parabolas.
//
// The shipping containers are normally well-organized, but things have fallen
// into mild disarray due to the recent weather. Even the barcodes on the
// shipping containers have been too damaged to read clearly!
//
// You'll need to repair the shipping container barcodes before you can track
// down the parabolas. You go to make a list of all of the existing barcodes,
// but one of the Elves seems to have anticipated this situation and has
// already put together the list (your puzzle input) for you.
//
// Each line of text in the list represents a single barcode. Barcodes consist
// of an ordered list of any of six colors: red (r), orange (o), yellow (y),
// green (g), blue (b), and violet (v).
//
// However, none of the barcodes are in good condition, and parts of the
// barcodes can't be read at all; whenever a color can't be determined, a
// question mark (?) is given instead.
//
// For example:
//
// rgbrgbrgbr
// ?rv
// o??v???y
// ??bg?v??
// ??b?????
// ???
//
// Because of the damage, all of the barcodes need to be reprinted. There is a
// barcode printer available, but it costs money to use due to a licensing
// agreement nobody can quite remember.
//
// Strangely, the barcode printer charges money per instruction and not based
// on the length of the barcode being printed. Each instruction consists of a
// single color, and once you push "print", it will repeat that list of
// instructions until it has produced a barcode of the desired length. (Once a
// barcode is printed, the printer's memory is cleared automatically, so you
// can't reuse instructions between barcodes.)
//
// So, to produce the barcode rgbrgbrgbr, you could provide the printer with
// the instructions rgbrgbrgbr, but that would be more expensive than
// necessary. Instead, you'll need to give it the shortest sequence of
// instructions possible. If you provide the printer with merely rgb, then it
// will repeat that sequence until the correct length is reached, producing
// exactly the desired output of rgbrgbrgbr (the final gb or any future rgbs
// are cut off automatically). So, the fewest instructions you could give the
// barcode printer to produce rgbrgbrgbr is 3.
//
// The next barcode, ?rv, contains an illegible color. These colors probably
// weren't important anyway, so you can have the barcode printer produce any
// color you like in those positions. So, while instructions like orv would
// cause the barcode to produce output matching the two known colors in the
// correct positions, you can be more efficient; the instructions vr would cost
// only 2 and produce the barcode vrv (cutting off the next rvrvrvr...),
// matching all of the known colors in the barcode you're trying to replace.
//
// The barcode o??v???y requires a minimum of five instructions to reproduce,
// such as ovyvo. These instructions would cause the barcode printer to produce
// ovyvoovy.
//
// The barcode ??bg?v?? requires a minimum of four instructions; one way to do
// this is with bvbg, producing bvbgbvbg.
//
// The barcode ??b????? requires a minimum of one instruction, b, which
// produces bbbbbbbb.
//
// The fully-illegible barcode ??? can be replaced by sending the printer any
// instructions, so the minimum number of required instructions is one (like,
// for example, r, which would produce rrr).
//
// So, in this example, the total number of instructions required to produce
// every barcode is 16 (3 + 2 + 5 + 4 + 1 + 1).
//
// Figure out the fewest number of instructions required to reprint each
// barcode in the list. What is the total number of required instructions?
//
//--- Part Two ---
//
// You give the Elves the barcode printer instructions, but there seems to have
// been a miscommunication. That document they gave you wasn't a list of
// barcodes - it was one barcode. They aren't sure how all the random newlines
// got in there.
//
// Start by removing all of the newlines in your document; this will leave you
// with the actual, very long barcode that needs reprinting. For example,
// suppose you were originally given this document:
//
// rro??
// ?g
// ?g???
// ??r?????
// ??g?
// ??
// yy?v?o
// ???v
// b?g??
// ?y??v?or
// ????r?o
// ??
// ?????
// ?r??v?r
//
// Removing the extra whitespace leaves you with this long barcode:
//
// rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r You
// still need to find the shortest sequence of instructions which causes the
// printer to eventually produce the barcode. In this example, this requires a
// minimum of 16 instructions, such as rrovbrgogryybvro.
//
// What is the fewest number of instructions required to reprint the single
// giant barcode?

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "common.c"

#define LINE_SIZE 128

// ============================== Part 1 ======================================

bool check_prefix_expansion(const char *barcode, const char *prefix) {
    int i = 0;
    size_t prefix_size = strlen(prefix);

    while (*barcode != '\0') {
        // The prefix is invalid if barcode char isn't '?' and doesn't coincide
        // with the current prefix character
        if (*barcode != '?' && *barcode != prefix[i]) return false;
        barcode++;
        i = (i + 1) % prefix_size;
    }

    return true;
}

// As with numbers, we can generate the successor of a specific color and 
// generate a carry if we cycle back to the first color
char next_color(char color, bool *carry) {
    char colors[] = "roygbv";
    size_t colors_size = strlen(colors);

    int i = 0;

    while (colors[i] != color) i++;

    color = colors[(i + 1) % colors_size];
    *carry = (color == colors[0] ? true : false);

    return color;
}

// This uses a kind of arithmetic to generate the next prefix from a pattern
// A prefix pattern is one with ? characters, while a literal one contains
// only specific colors.
// Returns false if there is no more prefixes to generate.
bool generate_next_prefix(const char *prefix_pattern, char *prefix_literal) {
    char colors[] = "roygbv";
    int prefix_size = strlen(prefix_pattern);

    bool carry = false;

    // Base case generate first prefix
    if (prefix_literal[0] == '\0') {
        strcpy(prefix_literal, prefix_pattern);
        for (int i = 0; i < prefix_size; i++) {
            if (prefix_literal[i] == '?') {
                // Replace all '?' with the first color
                prefix_literal[i] = colors[0];
            }
        }

        return true;
    }
    
    // We iterate and generate next color if there is a ? in the prefix
    // pattern. If there is no ?, there is only one possible prefix so we
    // return false at the end. If there is, we generate its next color and,
    // if there is a carry, search again for the next ?. If there is no more
    // ? or if we end with a carry after multiple next_color, we generated
    // all possible prefixes, so we return false.
    for (int i = 0; i < prefix_size; i++) {
        // Contrary to numbers, we generate successors of colors from
        // left to right
        if (prefix_pattern[i] == '?') {
            prefix_literal[i] = next_color(prefix_literal[i], &carry);
            if (!carry) {
                return true;
            } // With carry, we search for another '?'
        }
    }

    return false;
}

// We check all posible instanciation of a prefix pattern to see if one of 
// them fits the barcode
bool check_prefix_expansion_pattern(const char *barcode, const char *prefix_pattern) {
    static char *prefix_literal = NULL;
    static int prefix_literal_size = 0;

    int prefix_pattern_size = strlen(prefix_pattern);

    // We mantain a global allocation of prefix_literal to avoid multiple
    // mallocs
    if (prefix_literal_size <= prefix_pattern_size) {
        if (prefix_literal) {
            free(prefix_literal);
        }
        prefix_literal_size = prefix_pattern_size * 2;
        prefix_literal = malloc(sizeof(char) * prefix_literal_size);
        assert(prefix_literal);
    }

    prefix_literal[0] = '\0';
    bool end = false;

    do {
        end = !generate_next_prefix(prefix_pattern, prefix_literal);
        if (check_prefix_expansion(barcode, prefix_literal)) {
            return true;
        }
    } while (!end);

    // If none of the prefix literals matchs, then there is not match
    return false;
}

// It is possible to deduce some values of '?' in the pattern by sliding it in
// the barcode and check if there are necesary values, or discard the pattern
// altogether if there are conflicts.
// Return: True if OK, false if the pattern is impossible to match
bool reduce_pattern(const char *barcode, char *prefix_pattern) {
    int prefix_size = strlen(prefix_pattern);
    int i = 0;

    while (*barcode != '\0') {
        char barcode_ch = *barcode;
        char prefix_ch = prefix_pattern[i];

        bool possible_collapse = barcode_ch != '?' && prefix_ch == '?';
        bool pattern_conflict  = barcode_ch != '?' && prefix_ch != '?' &&
                                 barcode_ch != prefix_ch;

        if (possible_collapse) {
            // We collapse a '?' from prefix by necesity
            prefix_pattern[i] = barcode_ch;
        } else if (pattern_conflict) {
            // We found a conflict, the pattern is impossible to match
            return false;
        }

        i = (i + 1) % prefix_size;
        barcode++;
    }

    return true;
}

// Returns the size of the found prefix for a barcode
int compute_prefix_size(const char *barcode) {
    static char *prefix_pattern;
    static int prefix_size = 0;

    // First allcoation of prefix
    if (prefix_size == 0) {
        prefix_size = 32;
        prefix_pattern = malloc(sizeof(char) * prefix_size);
        assert(prefix_pattern);
        prefix_pattern[0] = '\0';
    }

    int current_prefix_size = 1;

    // Outer cycle is over prefix sizes
    while (true) {
        // Expand prefix if we filled it
        if (current_prefix_size >= prefix_size) {
            prefix_size *= 2;
            prefix_pattern = realloc(prefix_pattern, sizeof(char) * prefix_size);
            assert(prefix_pattern);
        }

        strncpy(prefix_pattern, barcode, current_prefix_size);
        prefix_pattern[current_prefix_size] = '\0';

        bool correct_prefix = reduce_pattern(barcode, prefix_pattern) &&
                              check_prefix_expansion_pattern(barcode, prefix_pattern);

        if (correct_prefix) {
            break;
        }

        current_prefix_size++;
    }

    return current_prefix_size;
}


int solve_part1(FILE *f) {
    int cost = 0;
    char line[LINE_SIZE];

    while (cgetline(f, line, LINE_SIZE) != EOF) {
        cost += compute_prefix_size(line);
    }

    rewind(f);
    return cost;
}

// ============================== Part 2 ======================================

int get_file_size(FILE *file) {
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    rewind(file);

    return size;
}


void parse_super_barcode(FILE *f, char *buffer, size_t buffer_size) {
    int ch = 0;
    buffer_size--; // Allocate space for '\0'

    while ((ch = fgetc(f)) != EOF) {
        if (ch != '\n') {
            *buffer++ = ch;
        }

        buffer_size--;
        assert(buffer_size > 0);
    }

    rewind(f);
    *buffer = '\0';
}

int solve_part2(FILE *f) {
    size_t super_barcode_capacity = get_file_size(f) + 10;
    char *super_barcode = malloc(sizeof(char) * super_barcode_capacity);
    assert(super_barcode);

    parse_super_barcode(f, super_barcode, super_barcode_capacity);

    return compute_prefix_size(super_barcode);
}

// ============================== Main ========================================

int main() {
    FILE *f = fopen("input", "r");
    assert(f);

    // Solve part 1
    int solution1 = solve_part1(f);
    printf("Part 1 solution: %i\n", solution1);

    // Solve part 2
    int solution2 = solve_part2(f);
    printf("Part 2 solution: %i\n", solution2);
    return 0;
}
