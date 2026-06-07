/* m6801-dis.c -- Motorola 6801 disassembly
   Copyright 2013-2026
   Free Software Foundation, Inc.
   Written by Ciaran Anscomb <xroar@6809.org.uk>

   This file is part of the GNU opcodes library.

   This library is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3, or (at your option)
   any later version.

   It is distributed in the hope that it will be useful, but WITHOUT
   ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
   or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public
   License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street - Fifth Floor, Boston,
   MA 02110-1301, USA.  */

#include "sysdep.h"
#include <stdio.h>

#include "opcode/m6801.h"
#include "disassemble.h"

#define FMT_INHERENT    M6801_FMT_INHERENT
#define FMT_DIRECT      M6801_FMT_DIRECT
#define FMT_IMM8        M6801_FMT_IMMEDIATE8
#define FMT_IMM16       M6801_FMT_IMMEDIATE16
#define FMT_IND         M6801_FMT_INDEXED
#define FMT_EXT         M6801_FMT_EXTENDED
#define FMT_REL8        M6801_FMT_RELATIVE8
#define FMT_INVALID     M6801_FMT_INVALID

/* Prototypes for local functions.  */
static int read_memory (bfd_vma, bfd_byte *, int, struct disassemble_info *);

static int
read_memory (bfd_vma memaddr, bfd_byte * buffer, int size,
             struct disassemble_info *info)
{
  int status;

  /* Get first byte.  Only one at a time because we don't know the
     size of the insn.  */
  status = (*info->read_memory_func) (memaddr, buffer, size, info);
  if (status != 0)
    {
      (*info->memory_error_func) (status, memaddr, info);
      return -1;
    }
  return 0;
}

static int
sex8 (unsigned v)
{
  return (int) (v & 0x7f) - (int) (v & 0x80);
}

static const struct m6801_opcode *
find_opcode(unsigned int code, const struct m6801_opcode *table, size_t table_size)
{
  for (size_t i = 0; i < table_size; ++i)
    {
      if (table[i].opcode != code)
        continue;
      return &table[i];
    }
  return NULL;
}

/*
 * Disassemble one instruction at address 'memaddr'.  Returns the number of
 * bytes used by that instruction.
 */

int
print_insn_m6801 (bfd_vma memaddr, struct disassemble_info *info)
{
  int status;
  bfd_byte buffer[4];
  unsigned int code;
  int pos = 0;
  const struct m6801_opcode *opcode = NULL;

  status = read_memory (memaddr, buffer, 1, info);
  if (status != 0)
    return status;
  memaddr++;
  pos++;

  code = buffer[0];

  /*
   * Scan the opcode table until we find the opcode with the
   * corresponding page.
   */

  if (!opcode)
    opcode = find_opcode (code, m6801_opcodes, m6801_num_opcodes);

  if (!opcode || (opcode->format & M6801_ADDRMODE_MASK) == FMT_INVALID)
    {
      /* Opcode not recognized.  */
      (*info->fprintf_func) (info->stream, "fcb\t$%02x", code);

      return pos;
    }

  /* We have found the opcode.  Extract the operand and print it.  */
  (*info->fprintf_func) (info->stream, "%s", opcode->name);

  if ((opcode->format & M6801_ADDRMODE_MASK) != FMT_INHERENT)
    (*info->fprintf_func) (info->stream, "\t");

  switch (opcode->format & M6801_ADDRMODE_MASK)
    {

      case FMT_INHERENT:
        break;

      case FMT_DIRECT:
        if (read_memory (memaddr, buffer, 1, info) != 0)
          return -1;
        memaddr++;
        pos++;
        (*info->fprintf_func) (info->stream, "<$%02x", buffer[0]);
        break;

      case FMT_IMM8:
        if (read_memory (memaddr, buffer, 1, info) != 0)
          return -1;
        memaddr++;
        pos++;
        (*info->fprintf_func) (info->stream, "#$%02x", buffer[0]);
        break;

      case FMT_IMM16:
        if (read_memory (memaddr, buffer, 2, info) != 0)
          return -1;
        memaddr += 2;
        pos += 2;
        (*info->fprintf_func) (info->stream, "#$%02x%02x", buffer[0],
                               buffer[1]);
        break;

        /* The complicated one - indexed addressing. */

      case FMT_IND:
          {
            unsigned int value = 0;
            if (read_memory (memaddr, buffer, 1, info) != 0)
              return -1;
            memaddr++;
            pos++;
            value = buffer[0];
            (*info->fprintf_func) (info->stream, "$%02x,x", value);
          }
        break;

      case FMT_EXT:
        if (read_memory (memaddr, buffer, 2, info) != 0)
          return -1;
        memaddr += 2;
        pos += 2;
        (*info->fprintf_func) (info->stream, "$%02x%02x", buffer[0],
                               buffer[1]);
        break;

      case FMT_REL8:
        if (read_memory (memaddr, buffer, 1, info) != 0)
          return -1;
        memaddr++;
        pos++;
        (*info->fprintf_func) (info->stream, "$%04x",
                               (unsigned) (memaddr +
                                           sex8 (buffer[0])) & 0xffff);
        break;

      default:
        break;

    }

  return pos;
}
