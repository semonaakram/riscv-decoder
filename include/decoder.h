#ifndef DECODER_H
#define DECODER_H

#include "common.h"

/* Decode a single instruction */
void decode_instruction(uint32_t instruction,
                        decoded_instruction_t *decoded);

/* Print decoded instruction */
void print_instruction(uint32_t address,
                       const decoded_instruction_t *decoded);

#endif