# RISC-V RV32I Instruction Decoder

A high-performance, robust command-line utility written in C to decode raw RISC-V RV32I machine code binaries into human-readable assembly instructions. This project serves as the front-end processing unit for a complete discrete CPU hardware simulator.

## Features
- **Comprehensive ISA Support**: Full decoding mechanics for R-type, I-type, S-type, B-type, U-type, and J-type instructions.
- **Resilient Decoding**: Unknown or malformed opcodes gracefully decode as `UNKNOWN` rather than crashing or faulting.
- **Architectural Integrity**: Accurate mathematical handling of sign extensions across asymmetric immediate field alignments (12-bit, 13-bit, 20-bit, and 21-bit values).
- **Leak-Free Memory Pipeline**: Memory layouts verified via Valgrind profiling tools to guarantee zero leaks.

---

## Repository Architecture

```text
riscv-decoder/
├── README.md               # Project overview and user manual
├── Makefile                # Build automation pipeline
├── .gitignore              # Version control untracked file configurations
├── include/                # Header Declarations
│   ├── common.h            # Global macros, data structures, and opcodes
│   ├── decoder.h           # Core decoding function prototypes
│   └── memory.h            # Binary asset ingestion system prototypes
├── src/                    # Source Implementation
│   ├── main.c              # Processing entry point and CLI wrapper
│   ├── decoder.c           # Instruction isolation and structural parse logic
│   └── memory.c            # Hex text stream file system operations
├── test/                   # Verification Suite
│   ├── test_decoder.c      # Unit testing framework framework
│   └── programs/           # Automated Hex fixtures
│       ├── r_type.hex
│       ├── i_type.hex
│       ├── branch.hex
│       └── mixed.hex
└── docs/
    └── DESIGN.md           # Engineering implementation journal