#include "../include/decoder.h"
#include <stdio.h>
#include <string.h>

/* Helper function to sign-extend an arbitrary bit-width number */
int32_t sign_extend(uint32_t value, int bits) {
    if (value & (1U << (bits - 1))) {
        return (int32_t)(value | (~0U << bits));
    }
    return (int32_t)value;
}

void decode_instruction(uint32_t instruction, decoded_instruction_t *decoded) {
    memset(decoded, 0, sizeof(decoded_instruction_t));
    decoded->raw = instruction;
    decoded->opcode = (opcode_t)OPCODE(instruction);
    
    // Default initializations
    decoded->type = TYPE_UNKNOWN;
    strcpy(decoded->mnemonic, "UNKNOWN");

    switch (decoded->opcode) {
        /* =====================================================
           R-TYPE INSTRUCTIONS
           ===================================================== */
        case OP_RTYPE: {
            decoded->type = TYPE_R;
            decoded->rd = RD(instruction);
            decoded->funct3 = FUNCT3(instruction);
            decoded->rs1 = RS1(instruction);
            decoded->rs2 = RS2(instruction);
            decoded->funct7 = FUNCT7(instruction);

            if (decoded->funct7 == 0x00) {
                switch (decoded->funct3) {
                    case 0x0: strcpy(decoded->mnemonic, "add"); break;
                    case 0x1: strcpy(decoded->mnemonic, "sll"); break;
                    case 0x2: strcpy(decoded->mnemonic, "slt"); break;
                    case 0x3: strcpy(decoded->mnemonic, "sltu"); break;
                    case 0x4: strcpy(decoded->mnemonic, "xor"); break;
                    case 0x5: strcpy(decoded->mnemonic, "srl"); break;
                    case 0x6: strcpy(decoded->mnemonic, "or"); break;
                    case 0x7: strcpy(decoded->mnemonic, "and"); break;
                }
            } else if (decoded->funct7 == 0x20) {
                switch (decoded->funct3) {
                    case 0x0: strcpy(decoded->mnemonic, "sub"); break;
                    case 0x5: strcpy(decoded->mnemonic, "sra"); break;
                }
            }
            break;
        }

        /* =====================================================
           I-TYPE (ARITHMETIC & JALR)
           ===================================================== */
        case OP_IMM: {
            decoded->type = TYPE_I;
            decoded->rd = RD(instruction);
            decoded->funct3 = FUNCT3(instruction);
            decoded->rs1 = RS1(instruction);
            
            uint32_t imm12 = EXTRACT_BITS(instruction, 31, 20);
            decoded->immediate = sign_extend(imm12, 12);

            switch (decoded->funct3) {
                case 0x0: strcpy(decoded->mnemonic, "addi"); break;
                case 0x2: strcpy(decoded->mnemonic, "slti"); break;
                case 0x3: strcpy(decoded->mnemonic, "sltiu"); break;
                case 0x4: strcpy(decoded->mnemonic, "xori"); break;
                case 0x6: strcpy(decoded->mnemonic, "ori"); break;
                case 0x7: strcpy(decoded->mnemonic, "andi"); break;
                case 0x1: 
                    if (EXTRACT_BITS(instruction, 31, 25) == 0x00) {
                        strcpy(decoded->mnemonic, "slli");
                        decoded->immediate = EXTRACT_BITS(instruction, 24, 20);
                    }
                    break;
                case 0x5: 
                    if (EXTRACT_BITS(instruction, 31, 25) == 0x00) {
                        strcpy(decoded->mnemonic, "srli");
                        decoded->immediate = EXTRACT_BITS(instruction, 24, 20);
                    } else if (EXTRACT_BITS(instruction, 31, 25) == 0x20) {
                        strcpy(decoded->mnemonic, "srai");
                        decoded->immediate = EXTRACT_BITS(instruction, 24, 20);
                    }
                    break;
            }
            break;
        }

        case OP_JALR: {
            decoded->type = TYPE_I;
            decoded->rd = RD(instruction);
            decoded->funct3 = FUNCT3(instruction);
            decoded->rs1 = RS1(instruction);
            uint32_t imm12 = EXTRACT_BITS(instruction, 31, 20);
            decoded->immediate = sign_extend(imm12, 12);
            if (decoded->funct3 == 0x0) strcpy(decoded->mnemonic, "jalr");
            break;
        }

        /* =====================================================
           I-TYPE (LOAD)
           ===================================================== */
        case OP_LOAD: {
            decoded->type = TYPE_I;
            decoded->rd = RD(instruction);
            decoded->funct3 = FUNCT3(instruction);
            decoded->rs1 = RS1(instruction);
            uint32_t imm12 = EXTRACT_BITS(instruction, 31, 20);
            decoded->immediate = sign_extend(imm12, 12);

            switch (decoded->funct3) {
                case 0x0: strcpy(decoded->mnemonic, "lb"); break;
                case 0x1: strcpy(decoded->mnemonic, "lh"); break;
                case 0x2: strcpy(decoded->mnemonic, "lw"); break;
                case 0x4: strcpy(decoded->mnemonic, "lbu"); break;
                case 0x5: strcpy(decoded->mnemonic, "lhu"); break;
            }
            break;
        }

        /* =====================================================
           S-TYPE (STORE)
           ===================================================== */
        case OP_STORE: {
            decoded->type = TYPE_S;
            decoded->funct3 = FUNCT3(instruction);
            decoded->rs1 = RS1(instruction);
            decoded->rs2 = RS2(instruction);
            
            uint32_t imm5 = RD(instruction);
            uint32_t imm7 = FUNCT7(instruction);
            uint32_t combined = (imm7 << 5) | imm5;
            decoded->immediate = sign_extend(combined, 12);

            switch (decoded->funct3) {
                case 0x0: strcpy(decoded->mnemonic, "sb"); break;
                case 0x1: strcpy(decoded->mnemonic, "sh"); break;
                case 0x2: strcpy(decoded->mnemonic, "sw"); break;
            }
            break;
        }

        /* =====================================================
           B-TYPE (BRANCH)
           ===================================================== */
        case OP_BRANCH: {
            decoded->type = TYPE_B;
            decoded->funct3 = FUNCT3(instruction);
            decoded->rs1 = RS1(instruction);
            decoded->rs2 = RS2(instruction);

            uint32_t b11   = EXTRACT_BITS(instruction, 7, 7);
            uint32_t b4_1  = EXTRACT_BITS(instruction, 11, 8);
            uint32_t b10_5 = EXTRACT_BITS(instruction, 30, 25);
            uint32_t b12   = EXTRACT_BITS(instruction, 31, 31);

            uint32_t combined = (b12 << 12) | (b11 << 11) | (b10_5 << 5) | (b4_1 << 1);
            decoded->immediate = sign_extend(combined, 13);

            switch (decoded->funct3) {
                case 0x0: strcpy(decoded->mnemonic, "beq"); break;
                case 0x1: strcpy(decoded->mnemonic, "bne"); break;
                case 0x4: strcpy(decoded->mnemonic, "blt"); break;
                case 0x5: strcpy(decoded->mnemonic, "bge"); break;
                case 0x6: strcpy(decoded->mnemonic, "bltu"); break;
                case 0x7: strcpy(decoded->mnemonic, "bgeu"); break;
            }
            break;
        }

        /* =====================================================
           U-TYPE (LUI, AUIPC)
           ===================================================== */
        case OP_LUI:   decoded->type = TYPE_U; strcpy(decoded->mnemonic, "lui");   break;
        case OP_AUIPC: decoded->type = TYPE_U; strcpy(decoded->mnemonic, "auipc"); break;

        /* =====================================================
           J-TYPE (JAL)
           ===================================================== */
        case OP_JAL: {
            decoded->type = TYPE_J;
            decoded->rd = RD(instruction);
            strcpy(decoded->mnemonic, "jal");

            uint32_t j19_12 = EXTRACT_BITS(instruction, 19, 12);
            uint32_t j11    = EXTRACT_BITS(instruction, 20, 20);
            uint32_t j10_1  = EXTRACT_BITS(instruction, 30, 21);
            uint32_t j20    = EXTRACT_BITS(instruction, 31, 31);

            uint32_t combined = (j20 << 20) | (j19_12 << 12) | (j11 << 11) | (j10_1 << 1);
            decoded->immediate = sign_extend(combined, 21);
            break;
        }
        
        default:
            decoded->type = TYPE_UNKNOWN;
            break;
    }

    // Capture standalone structures for U-Types if valid
    if (decoded->type == TYPE_U) {
        decoded->rd = RD(instruction);
        decoded->immediate = (int32_t)(instruction & 0xFFFFF000);
    }
}

void print_instruction(uint32_t address, const decoded_instruction_t *decoded) {
    if (decoded->type == TYPE_UNKNOWN) {
        printf("0x%08X %08X  %-7s\n", address, decoded->raw, decoded->mnemonic);
        return;
    }

    printf("0x%08X %08X  %-7s ", address, decoded->raw, decoded->mnemonic);

    switch (decoded->type) {
        case TYPE_R:
            printf("x%d, x%d, x%d\n", decoded->rd, decoded->rs1, decoded->rs2);
            break;
        case TYPE_I:
            if (decoded->opcode == OP_LOAD || decoded->opcode == OP_JALR) {
                printf("x%d, %d(x%d)\n", decoded->rd, decoded->immediate, decoded->rs1);
            } else {
                printf("x%d, x%d, %d\n", decoded->rd, decoded->rs1, decoded->immediate);
            }
            break;
        case TYPE_S:
            printf("x%d, %d(x%d)\n", decoded->rs2, decoded->immediate, decoded->rs1);
            break;
        case TYPE_B:
            printf("x%d, x%d, %d\n", decoded->rs1, decoded->rs2, decoded->immediate);
            break;
        case TYPE_U:
            printf("x%d, 0x%X\n", decoded->rd, (decoded->immediate >> 12) & 0xFFFFF);
            break;
        case TYPE_J:
            printf("x%d, %d\n", decoded->rd, decoded->immediate);
            break;
        default:
            printf("\n");
            break;
    }
}