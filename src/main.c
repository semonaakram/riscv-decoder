#include "../include/common.h"
#include "../include/decoder.h"
#include "../include/memory.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <hex_file_path>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Stack-allocated instruction buffer representing execution scope memory
    uint32_t *instruction_memory = malloc(sizeof(uint32_t) * MEMORY_SIZE);
    if (!instruction_memory) {
        fprintf(stderr, "Memory allocation failed.\n");
        return EXIT_FAILURE;
    }

    printf("RISC-V RV32I Instruction Decoder\n");
    printf("================================\n");

    int loaded = load_hex_file(argv[1], instruction_memory, MEMORY_SIZE);
    if (loaded < 0) {
        free(instruction_memory);
        return EXIT_FAILURE;
    }

    printf("Loaded %d instructions from %s\n\n", loaded, argv[1]);

    // Counters for analytics output
    int valid_count = 0;
    int unknown_count = 0;

    printf("Addr       Hex        Assembly\n");
    printf("---------- ---------- -------------------------\n");
    
    for (int i = 0; i < loaded; i++) {
        decoded_instruction_t decoded;
        decode_instruction(instruction_memory[i], &decoded);
        
        if (decoded.type == TYPE_UNKNOWN) {
            unknown_count++;
        } else {
            valid_count++;
        }
        
        print_instruction((uint32_t)(i * 4), &decoded);
    }

    printf("\nDecoded %d instructions (%d valid, %d unknown)\n", loaded, valid_count, unknown_count);

    free(instruction_memory);
    return EXIT_SUCCESS;
}