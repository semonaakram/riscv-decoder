#include "../include/decoder.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>

void test_r_type() {
    decoded_instruction_t decoded;
    // add x1, x2, x3 -> 0x003100B3
    decode_instruction(0x003100B3, &decoded);
    assert(decoded.type == TYPE_R);
    assert(strcmp(decoded.mnemonic, "add") == 0);
    assert(decoded.rd == 1);
    assert(decoded.rs1 == 2);
    assert(decoded.rs2 == 3);
    printf("test_r_type passed!\n");
}

void test_i_type() {
    decoded_instruction_t decoded;
    // addi x2, x0, 5 -> 0x00500113
    decode_instruction(0x00500113, &decoded);
    assert(decoded.type == TYPE_I);
    assert(strcmp(decoded.mnemonic, "addi") == 0);
    assert(decoded.rd == 2);
    assert(decoded.rs1 == 0);
    assert(decoded.immediate == 5);
    printf("test_i_type passed!\n");
}

int main() {
    printf("Starting Unit Tests...\n");
    test_r_type();
    test_i_type();
    printf("All basic structural tests passed successfully.\n");
    return 0;
}