# Two-Pass Assembler (ANSI C)

A modular two-pass assembler implemented in strict **ANSI C (C90)** for a custom 15-bit microprocessor architecture. The project translates human-readable assembly source files (`.as`) into binary machine code object files (`.ob`), along with symbol linkage tables (`.ent`, `.ext`).

## Architecture & Pipeline

The assembler processes input files through three distinct stages:

1. **Pre-Assembler (Macro Expansion - `macro.c`):**
   - Scans `.as` source files for `macr` / `endmacr` blocks.
   - Validates macro names against reserved instructions, directives, registers, and labels.
   - Expands all macro invocations into an intermediate `.am` file.

2. **First Pass (`first_step.c`):**
   - Constructs the symbol table (`Label`), tracking instruction addresses (`IC` starting at `100`) and data counters (`DC`).
   - Validates syntax, operand counts, comma placement, and addressing modes (Immediate `#`, Direct Label, Indirect Register `*r0-*r7`, Direct Register `r0-r7`).
   - Registers `.entry` and `.extern` directives while detecting symbol conflicts.

3. **Second Pass (`second_step.c`):**
   - Resolves forward-referenced label addresses in the instruction image.
   - Encodes instructions, operands, and data (`.data`, `.string`) into 15-bit binary words (using two's complement for negative integers).
   - Outputs `.ob` (object code), `.ent` (internal entry symbols), and `.ext` (external symbol references).

## Security & Code Quality Highlights
- **Memory Management:** Dynamic allocation (`malloc`, `calloc`, `realloc`) with explicit error handling and cleanup routines (`free_label`, `free_entry`, `free_extern`) to prevent memory leaks.
- **Buffer Overflow Mitigation:** Enforced strict bounds checking (`strncpy`) on file paths, macro identifiers, and line buffers.
- **Strict Standard Compliance:** Compiles cleanly under `-Wall -ansi -pedantic`.

## Build & Usage

### Prerequisites
- GCC compiler and `make` (Linux / WSL environment)

### Compilation
```bash
make
