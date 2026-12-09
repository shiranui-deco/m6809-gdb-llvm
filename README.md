# m6809-gdb-llvm

MC6809 / HD6309 target for GNU GDB (based on `m6809-17` by Ciaran Anscomb), extended with **DWARF CFI frame unwinding and register mapping support for `llvm-mc6809` (Clang/LLVM)**.

## Overview
### Example: Source-Level Debugging in VS Code
Debugging a C program compiled with `llvm-mc6809` on a Fujitsu FM77AV emulator via GDB remote stub. Local variables (`a`, `b`, `sum`), 6809 CPU registers, and call stack unwinding work natively in VS Code:
<img width="1239" height="762" alt="clang" src="https://github.com/user-attachments/assets/52b86186-ae69-4744-a75d-8ad35bac720c" />
The upstream `m6809-gdb` operates primarily as an assembly-level debugger without high-level call stack unwinding. This fork (`main` branch) adds target-dependent support in `gdb/m6809-tdep.c` so that C programs compiled with `llvm-mc6809` can be debugged at the source level:

- **DWARF Register Mapping (`m6809_dwarf2_reg_to_regnum`)**: Maps `llvm-mc6809` DWARF register numbers (`r0`–`r9`) to GDB's MC6809 registers (`X, Y, U, S, PC, A, B, DP, CC`).
- **DWARF CFI & Prologue Frame Unwinding (`dwarf2_append_unwinders` / `m6809_frame_unwind`)**: Enables native source-level step-over (`next` / `F10`), backtraces (`bt`), and local variable inspection (`DW_OP_fbreg`).
- **Line Ending Normalization**: Normalized script files to LF for clean builds on Linux / Docker environments.

## Branches

- **`baseline`**: Unmodified upstream source (`m6809-17` branch from [6809.org.uk](https://6809.org.uk)).
- **`main`**: Active branch with `llvm-mc6809` DWARF frame unwinding support.

## Build Instructions

```bash
mkdir build && cd build
../configure \
  --target=m6809-unknown-none \
  --program-prefix=m6809- \
  --prefix=/usr/local \
  --disable-binutils \
  --disable-ld \
  --disable-gas \
  --disable-gprof \
  --disable-sim \
  --disable-werror
make -j"\$(nproc)" all-gdb
make install-gdb
```

## License

This project is licensed under the **GNU General Public License v3 (GPLv3)**, inherited from GNU GDB and Ciaran Anscomb's `m6809-gdb`. See `COPYING3` for details.

## Note on Support
This project was created primarily for my personal Fujitsu FM-7 development environment and is provided "as is". While I hope it is useful to other 6809 developers, please note that I have limited capacity to provide individual technical support. Bug reports and pull requests are welcome!
