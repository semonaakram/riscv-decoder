````markdown
# RISC-V RV32I Instruction Decoder Architectural Design Specification

This document details the critical engineering choices, bitwise manipulation algorithms, and structural paradigms applied to fulfill the requirements for this hardware-accurate software decoder.

---

# 1. Bitwise Extraction & Decomposition Philosophy

In computer architecture simulations, relying on C struct bitfields introduces high vulnerability to compiler-specific optimization, packing behavior, and host machine endianness variations. To ensure strict cross-platform compilation reliability, this decoder utilizes a robust function-like macro to cleanly slice out required instruction segments:

```c
#define EXTRACT_BITS(value, high, low) \
    (((value) >> (low)) & ((1U << ((high) - (low) + 1)) - 1))
```

This macro acts as a universal hardware masking emulator, enabling safe extraction of complex instruction fields such as:

- `opcode`
- `rd`
- `rs1`
- `rs2`
- `funct3`
- `funct7`

Using explicit bit masking instead of compiler-generated bitfields guarantees deterministic behavior across different compilers and architectures.

---

# 2. Immediate Field Reconstruction Mechanics

The RISC-V ISA intentionally distributes immediate fields across multiple, non-contiguous instruction bits. This layout simplifies hardware implementation by placing the sign bit consistently at bit 31 of every instruction format.

Because of this organization, the decoder reconstructs immediate values by extracting the scattered components, shifting them into their proper positions, combining them, and finally performing sign extension.

## B-Type Instructions (Conditional Branches)

Branch instructions encode signed offsets that always point to half-word aligned addresses (multiples of two). Consequently, bit 0 of the immediate is implicitly zero.

The remaining immediate bits are stored as follows:

| Immediate Bit | Instruction Bit |
|--------------:|----------------:|
| 12 | 31 |
| 11 | 7 |
| 10–5 | 30–25 |
| 4–1 | 11–8 |

The decoder reconstructs the complete 13-bit immediate using the following procedure:

```c
uint32_t b11   = EXTRACT_BITS(instruction, 7, 7);
uint32_t b4_1  = EXTRACT_BITS(instruction, 11, 8);
uint32_t b10_5 = EXTRACT_BITS(instruction, 30, 25);
uint32_t b12   = EXTRACT_BITS(instruction, 31, 31);

uint32_t combined =
    (b12 << 12) |
    (b11 << 11) |
    (b10_5 << 5) |
    (b4_1 << 1);

decoded->immediate = sign_extend(combined, 13);
```

Each field is independently extracted, shifted into its architectural position, merged into a contiguous immediate value, and finally passed to the sign-extension routine.

---

## J-Type Instructions (Unconditional Jumps)

The `jal` instruction stores its 20-bit signed offset across four separate bit regions.

The decoder follows the same reconstruction strategy:

1. Extract each fragmented field.
2. Shift each field into its correct position.
3. Merge the fields into one 21-bit immediate.
4. Apply sign extension.

This process accurately reproduces the jump destination specified by the RISC-V ISA.

---

# 3. Parametric Sign-Extension Architecture

Different instruction formats use immediates of different widths:

| Instruction Type | Immediate Width |
|------------------|----------------:|
| I-Type | 12 bits |
| S-Type | 12 bits |
| B-Type | 13 bits |
| U-Type | 20 bits |
| J-Type | 21 bits |

Since standard C casting does not automatically extend arbitrary-width signed integers, the decoder implements a parameterized sign-extension function:

```c
int32_t sign_extend(uint32_t value, int bits)
{
    if (value & (1U << (bits - 1)))
    {
        return (int32_t)(value | (~0U << bits));
    }

    return (int32_t)value;
}
```

The function checks whether the most significant bit of the immediate is set.

- If the sign bit is **1**, the function fills the remaining upper bits with ones to preserve the two's complement negative representation.
- If the sign bit is **0**, the value is returned unchanged.

Using a single generalized routine simplifies the decoder and avoids duplicated sign-extension logic for each instruction format.

---

# 4. Subsystem Topology and Flow

The decoder is organized into three independent modules, each with a clearly defined responsibility.

```text
+------------------+       +---------------------+       +----------------------+
|     memory.c     | ----> |      decoder.c      | ----> |        main.c        |
+------------------+       +---------------------+       +----------------------+
| File System I/O  |       | Bitfield Extraction |       | Driver Orchestration |
| Hex Stream Parse |       | Mnemonic Mappings   |       | Statistics Tracking  |
| Memory Storage   |       | Instruction Decode  |       | Program Execution    |
+------------------+       +---------------------+       +----------------------+
```

## Memory Pipeline (`memory.c`)

The memory subsystem is responsible for:

- Opening the input hex file.
- Reading one hexadecimal instruction per line.
- Converting each line into a 32-bit instruction.
- Storing instructions in a contiguous memory buffer.
- Preventing buffer overflow by enforcing maximum instruction limits.

This module isolates all file I/O operations from the decoder logic.

---

## Decoder Engine (`decoder.c`)

The decoder operates entirely on loaded instruction words.

Its responsibilities include:

- Extracting instruction fields using bit masks.
- Identifying the instruction format.
- Decoding opcode, `funct3`, and `funct7`.
- Reconstructing immediate values.
- Performing sign extension.
- Mapping binary encodings to assembly mnemonics.
- Populating the `decoded_instruction_t` structure.
- Formatting decoded instructions for output.

Separating decoding logic into its own module improves maintainability and allows future ISA extensions to be implemented with minimal impact on the rest of the system.

---

## Driver (`main.c`)

The main program coordinates the overall execution flow.

Its responsibilities include:

1. Parsing command-line arguments.
2. Invoking the memory loader.
3. Iterating through every loaded instruction.
4. Calling the decoder for each instruction.
5. Printing formatted assembly output.
6. Tracking decoding statistics.
7. Reporting unknown instructions.
8. Ensuring graceful program termination.

Keeping orchestration logic separate from decoding and memory management improves readability and supports modular testing.

---

# Overall Design Philosophy

The project follows a modular architecture that separates memory management, instruction decoding, and program control into independent components. This design improves maintainability, simplifies testing, and enables future support for additional RISC-V instruction set extensions without requiring major structural changes.

Bit-level manipulation is performed exclusively through explicit masking and shifting operations, ensuring deterministic behavior across platforms while closely modeling the hardware implementation defined by the RV32I specification.
````
