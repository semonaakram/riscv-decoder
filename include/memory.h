#ifndef MEMORY_H
#define MEMORY_H

#include "common.h"

/* Load a hex program into memory */

int load_hex_file(const char *filename,
                  uint32_t *instructions,
                  size_t max_instructions);

/* Print loaded instructions */

void dump_memory(const uint32_t *instructions,
                 size_t count);

#endif