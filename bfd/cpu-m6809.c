/* BFD support for the Motorola 6809 processor
   Copyright (C) 2013-2024 Free Software Foundation, Inc.

   This file is part of BFD, the Binary File Descriptor library.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street - Fifth Floor, Boston,
   MA 02110-1301, USA.  */

#include "sysdep.h"
#include "bfd.h"
#include "libbfd.h"

static const bfd_arch_info_type bfd_h6309_arch =
{
  16,	/* Bits in a word.  */
  16,	/* Bits in an address.  */
  8,	/* Bits in a byte.  */
  bfd_arch_m6809,
  bfd_mach_h6309,
  "m6809",
  "h6309",
  0, /* Section alignment power.  */
  false,
  bfd_default_compatible,
  bfd_default_scan,
  bfd_arch_default_fill,
  NULL,
  0 /* Maximum offset of a reloc from the start of an insn.  */
};

const bfd_arch_info_type bfd_m6809_arch =
{
  16,	/* Bits in a word.  */
  16,	/* Bits in an address.  */
  8,	/* Bits in a byte.  */
  bfd_arch_m6809,
  bfd_mach_m6809,
  "m6809",
  "m6809",
  0, /* Section alignment power.  */
  true,
  bfd_default_compatible,
  bfd_default_scan,
  bfd_arch_default_fill,
  &bfd_h6309_arch,
  0 /* Maximum offset of a reloc from the start of an insn.  */
};
