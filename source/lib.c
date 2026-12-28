#include <assert.h>
#include <stdint.h>
#include <stddef.h>

/*
 * The buffer is an array of bytes, representing the cells of the automaton.
 * Blocks are composed of two cells.
 * Size is the (nonzero) number of cells in the buffer.
 * There must be a whole number of blocks, so it's always even.
 * The even and odd rules are the transformations applied for each of the blocks.
 * Blocks are considered to be 'even' if their first cell's index is even (including 0).
 * They are considered to be 'odd' if their first cell's index is odd.
 * The rules are arrays, representing transformations like:
 *
 * in    out
 * --    ---
 * 00 ->  01
 * 01 ->  11
 * 10 ->  00
 * 11 ->  10
 * 
 * (rule value in this example: {0, 1, 1, 1, 0, 0, 1, 0})
 * The input column is always the same and does not need to be included.
 */

void step(uint8_t *buffer, uint32_t size, uint8_t even_rule_index, uint8_t odd_rule_index)
{
    assert(buffer != NULL);
    assert(size > 2);
    assert(size % 2 == 0);
    assert(even_rule_index < 24);
    assert(odd_rule_index < 24);

    static const uint8_t rules[24][8] = {
        {0, 0, 0, 1, 1, 0, 1, 1},
        {0, 0, 0, 1, 1, 1, 1, 0},
        {0, 0, 1, 0, 0, 1, 1, 1},
        {0, 0, 1, 0, 1, 1, 0, 1},
        {0, 0, 1, 1, 0, 1, 1, 0},
        {0, 0, 1, 1, 1, 0, 0, 1},
        {0, 1, 0, 0, 1, 0, 1, 1},
        {0, 1, 0, 0, 1, 1, 1, 0},
        {0, 1, 1, 0, 0, 0, 1, 1},
        {0, 1, 1, 0, 1, 1, 0, 0},
        {0, 1, 1, 1, 0, 0, 1, 0},
        {0, 1, 1, 1, 1, 0, 0, 0},
        {1, 0, 0, 0, 0, 1, 1, 1},
        {1, 0, 0, 0, 1, 1, 0, 1},
        {1, 0, 0, 1, 0, 0, 1, 1},
        {1, 0, 0, 1, 1, 1, 0, 0},
        {1, 0, 1, 1, 0, 0, 0, 1},
        {1, 0, 1, 1, 0, 1, 0, 0},
        {1, 1, 0, 0, 0, 1, 1, 0},
        {1, 1, 0, 0, 1, 0, 0, 1},
        {1, 1, 0, 1, 0, 0, 1, 0},
        {1, 1, 0, 1, 1, 0, 0, 0},
        {1, 1, 1, 0, 0, 0, 0, 1},
        {1, 1, 1, 0, 0, 1, 0, 0},
    };

    const uint8_t *even_rule = rules[even_rule_index];
    const uint8_t *odd_rule = rules[odd_rule_index];

    for (uint32_t i = 0; i <= size-2; i+=2) {
        uint8_t index = buffer[i]*2 + buffer[i+1];
        
        buffer[i] = even_rule[index*2 + 0];
        buffer[i+1] = even_rule[index*2 + 1];
    }

    for (uint32_t i = 1; i <= size-3; i+=2) {
        uint8_t index = buffer[i]*2 + buffer[i+1];
        
        buffer[i] = odd_rule[index*2 + 0];
        buffer[i+1] = odd_rule[index*2 + 1];
    }

    uint8_t index = buffer[size-1]*2 + buffer[0];

    buffer[size-1] = odd_rule[index*2 + 0];
    buffer[0] = odd_rule[index*2 + 1];
}
