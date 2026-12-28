#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

#include "lib.h"

int main(int argc, char **argv)
{
    if (argc < 5) {
        fprintf(
            stderr,
            "Usage:\n"
            "%s <INITIAL STATE> <EVEN RULE> <ODD RULE> <NUMBER OF ITERATIONS>\n"
            "INITIAL STATE: A string of '0's (0x30) and '1's (0x31) representing the initial state of the automaton.\n"
            "EVEN RULE: A number from 0 to 23 included representing the transformation which will be applied to even blocks.\n"
            "ODD RULE: Same as EVEN RULE, but applied to odd blocks.\n"
            "NUMBER OF ITERATIONS: A number from 1 up to 2^32-1 included, representing the number of steps the automaton should run for.\n",
            argv[0]);
        return 1;
    }

    int result;

    uint8_t *buffer = (uint8_t*)argv[1];
    
    uint8_t even_rule;
    result = sscanf(argv[2], "%" SCNu8, &even_rule);

    if (result != 1 || even_rule > 23) {
        fputs("Rules must be integers between 0 and 23 included.\n", stderr);
        return 1;
    }

    uint8_t odd_rule;
    result = sscanf(argv[3], "%" SCNu8, &odd_rule);

    if (result != 1 || odd_rule > 23) {
        fputs("Rules must be integers between 0 and 23 included.\n", stderr);
        return 1;
    }

    uint32_t iterations;
    result = sscanf(argv[4], "%" SCNu32, &iterations);

    if (result != 1 || iterations == 0) {
        fputs("Iterations should be an integer between 1 and 2^32-1 included.\n", stderr);
        return 1;
    }

    uint32_t size = 0;

    while (buffer[size]) {
        if (buffer[size] != '0' && buffer[size] != '1') {
            fputs("The initial state should only contain '0's (0x30) and '1's (0x31).\n", stderr);
            return 1;
        }

        buffer[size] -= '0';
        size += 1;
    }

    if (size <= 2) {
        fputs("The initial state should contain at least 4 cells.\n", stderr);
        return 1;
    }

    if (size % 2 != 0) {
        fputs("The initial state should contain an even number of cells (bytes).\n", stderr);
        return 1;
    }

    for (uint32_t i = 0; i < iterations; ++i) {
        step(buffer, size, even_rule, odd_rule);

        for (uint32_t j = 0; j < size; ++j) {
            putchar(buffer[j] + '0');
        }
        putchar('\n');
    }

    return 0;
}
