/* m6801.h -- Header file for Motorola 6809 opcode table
   Copyright 2013-2026
   Free Software Foundation, Inc.
   Written by Ciaran Anscomb <xroar@6809.org.uk>

   This file is part of GDB, GAS, and the GNU binutils.

   GDB, GAS, and the GNU binutils are free software; you can redistribute
   them and/or modify them under the terms of the GNU General Public
   License as published by the Free Software Foundation; either version 3,
   or (at your option) any later version.

   GDB, GAS, and the GNU binutils are distributed in the hope that they
   will be useful, but WITHOUT ANY WARRANTY; without even the implied
   warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See
   the GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this file; see the file COPYING3.  If not, write to the Free
   Software Foundation, 51 Franklin Street - Fifth Floor, Boston,
   MA 02110-1301, USA.  */

#ifndef _OPCODE_M6801_H
#define _OPCODE_M6801_H

/* Condition Code register flags.  */

#define M6801_CC_H      (0x20)  // Half carry flag
#define M6801_CC_I      (0x10)  // IRQ mask
#define M6801_CC_N      (0x08)  // Negative
#define M6801_CC_Z      (0x04)  // Zero
#define M6801_CC_V      (0x02)  // Overflow
#define M6801_CC_C      (0x01)  // Carry

/*
 * 6801 operand formats as stored in the m6801_opcode table.  These flags do
 * not correspond to anything in the 6801.
 */

/* Bits 0-3: addressing mode.  */

#define M6801_ADDRMODE_MASK     (15 << 0)

#define M6801_FMT_INHERENT      (0 << 0)  // No operand
#define M6801_FMT_DIRECT        (1 << 0)  // Direct page addressing
#define M6801_FMT_IMMEDIATE8    (2 << 0)  // 8-bit immediate value
#define M6801_FMT_IMMEDIATE16   (3 << 0)  // 16-bit immediate value
#define M6801_FMT_INDEXED       (4 << 0)  // Indexed addressing
#define M6801_FMT_EXTENDED      (5 << 0)  // Extended addressing
#define M6801_FMT_RELATIVE8     (6 << 0)  // 8-bit relative address
#define M6801_FMT_INVALID       (15 << 0) // Invalid op-code in this arch

/* The opcode table.  */

struct m6801_opcode
{
  const char *name;     // Op-code name
  long format;          // Bitfields comprised of above macros
  unsigned int opcode;
};

extern const struct m6801_opcode m6801_opcodes[];
extern const size_t m6801_num_opcodes;

#endif /* _OPCODE_M6801_H */
