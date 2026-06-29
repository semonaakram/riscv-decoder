#include "../include/decoder.h"
#include "../include/memory.h"
#include <stdio.h>
#include <stdlib.h>

int load_hex_file(const char *filename, uint32_t *instructions, size_t max_instructions) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening hex file");
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    size_t count = 0;

    while (fgets(line, sizeof(line), file) && count < max_instructions) {
        // Skip empty lines or comment configurations if present
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '#') {
            continue;
        }
        
        uint32_t val;
        if (sscanf(line, "%x", &val) == 1) {
            instructions[count++] = val;
        }
    }

    fclose(file);
    return (int)count;
}

void dump_memory(const uint32_t *instructions, size_t count) {
    printf("Addr       Hex        Assembly\n");
    printf("---------- ---------- -------------------------\n");
    for (size_t i = 0; i < count; i++) {
        decoded_instruction_t decoded;
        decode_instruction(instructions[i], &decoded);
        print_instruction((uint32_t)(i * 4), &decoded);
    }
}