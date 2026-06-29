#ifndef COMMON_H
#define COMMON_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

/* =====================================================
   Project Constants
   ===================================================== */

#define MEMORY_SIZE        65536
#define NUM_REGISTERS      32
#define MAX_LINE_LENGTH    64

/* =====================================================
   RISC-V Opcodes
   ===================================================== */

typedef enum
{
    OP_LOAD    = 0x03,
    OP_IMM     = 0x13,
    OP_AUIPC   = 0x17,
    OP_STORE   = 0x23,
    OP_RTYPE   = 0x33,
    OP_LUI     = 0x37,
    OP_BRANCH  = 0x63,
    OP_JALR    = 0x67,
    OP_JAL     = 0x6F,
    OP_SYSTEM  = 0x73

} opcode_t;

/* =====================================================
   Instruction Types
   ===================================================== */

typedef enum
{
    TYPE_R,
    TYPE_I,
    TYPE_S,
    TYPE_B,
    TYPE_U,
    TYPE_J,
    TYPE_UNKNOWN

} instruction_type_t;

/* =====================================================
   ALU Operations
   ===================================================== */

typedef enum
{
    ALU_ADD,
    ALU_SUB,
    ALU_AND,
    ALU_OR,
    ALU_XOR,
    ALU_SLL,
    ALU_SRL,
    ALU_SRA,
    ALU_SLT,
    ALU_SLTU,
    ALU_NONE

} alu_operation_t;

/* =====================================================
   Decoded Instruction
   ===================================================== */

typedef struct
{
    uint32_t raw;

    opcode_t opcode;

    instruction_type_t type;

    uint32_t rd;
    uint32_t rs1;
    uint32_t rs2;

    uint32_t funct3;
    uint32_t funct7;

    int32_t immediate;

    char mnemonic[16];

} decoded_instruction_t;

/* =====================================================
   Bit Extraction Macros
   ===================================================== */

#define EXTRACT_BITS(value, high, low) \
    (((value) >> (low)) & ((1U << ((high)-(low)+1)) - 1))

#define OPCODE(x) EXTRACT_BITS(x,6,0)
#define RD(x)     EXTRACT_BITS(x,11,7)
#define FUNCT3(x) EXTRACT_BITS(x,14,12)
#define RS1(x)    EXTRACT_BITS(x,19,15)
#define RS2(x)    EXTRACT_BITS(x,24,20)
#define FUNCT7(x) EXTRACT_BITS(x,31,25)

/* =====================================================
   Helper Function
   ===================================================== */

int32_t sign_extend(uint32_t value, int bits);

#endif