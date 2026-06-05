/* Target-dependent code for Motorola 6809.

   Copyright (C) 1999-2026 Free Software Foundation, Inc.

   68HC11 code contributed by Stephane Carrez, stcarrez@nerim.fr
   Adapted to 6809 by Ciaran Anscomb <xroar@6809.org.uk>

   This file is part of GDB.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <http://www.gnu.org/licenses/>.  */


#include "extract-store-integer.h"
#include "frame.h"
#include "frame-unwind.h"
#include "frame-base.h"
#include "trad-frame.h"
#include "symtab.h"
#include "gdbtypes.h"
#include "cli/cli-cmds.h"
#include "gdbcore.h"
#include "value.h"
#include "inferior.h"
#include "dis-asm.h"
#include "symfile.h"
#include "objfiles.h"
#include "arch-utils.h"
#include "regcache.h"
#include "gdbarch.h"

#include "target.h"
#include "opcode/m6809.h"

#include "target-descriptions.h"
#include "features/m6809.c"
#include "features/h6309.c"

/* Register numbers.  */

enum m6809_regnum
{
  M6809_CC_REGNUM,
  M6809_A_REGNUM,
  M6809_B_REGNUM,
  M6809_DP_REGNUM,
  M6809_X_REGNUM,
  M6809_Y_REGNUM,
  M6809_U_REGNUM,
  M6809_S_REGNUM,
  M6809_PC_REGNUM,
  M6809_NUM_REGS
};

enum h6309_regnum
{
  H6309_MD_REGNUM = M6809_NUM_REGS,
  H6309_E_REGNUM,
  H6309_F_REGNUM,
  H6309_V_REGNUM,
  H6309_NUM_REGS
};

#define M6809_REG_SIZE  (2)

struct m6809_gdbarch_tdep : gdbarch_tdep_base
  {
  };

/* Register names.  */

static const char *const m6809_reg_names[] = {
  // MC6809 registers
  "cc", "a", "b", "dp", "x", "y", "u", "s", "pc",
  // HD6309 registers
  "md", "e", "f", "v"
};

/* Return name of register at index reg_nr.  */

static const char *
m6809_register_name (struct gdbarch *gdbarch, int reg_nr)
{
  if (reg_nr < 0 || reg_nr >= ARRAY_SIZE (m6809_reg_names))
    return NULL;

  return m6809_reg_names[reg_nr];
}

/* Return the GDB type object for the "standard" data type
   of data in register N.  */

static struct type *
m6809_register_type (struct gdbarch *gdbarch, int reg_nr)
{
  return builtin_type (gdbarch)->builtin_data_ptr;
}

constexpr gdb_byte *m6809_break_insn = NULL;

typedef BP_MANIPULATION (m6809_break_insn) m6809_breakpoint;

/* 6809 prologue analysis (none).  */

static CORE_ADDR
m6809_skip_prologue (struct gdbarch *gdbarch, CORE_ADDR pc)
{
  return pc;
}

// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

static void
m6809_frame_this_id (const frame_info_ptr &this_frame,
		     void **this_prologue_cache, struct frame_id *this_id)
{
  *this_id = outer_frame_id;
}

static struct value *
m6809_frame_prev_register (const frame_info_ptr &this_frame,
			   void **this_prologue_cache, int regnum)
{
  return frame_unwind_got_optimized (this_frame, regnum);
}

static const struct frame_unwind_legacy m6809_frame_unwind = {
  "m6809 prologue",
  NORMAL_FRAME,
  FRAME_UNWIND_ARCH,
  default_frame_unwind_stop_reason,
  m6809_frame_this_id,
  m6809_frame_prev_register,
  NULL,
  default_frame_sniffer
};

// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

static void
m6809_store_return_value (struct type *type, struct regcache *regcache,
                            const gdb_byte *valbuf)
{
  int len = type->length ();

  /* First argument is passed in X register.  */
  if (len <= 2)
    regcache->raw_write_part (M6809_X_REGNUM, 2 - len, len, valbuf);
  else
    error (_("return of value > 2 is not supported."));
}

/* Given a return value in `regcache' with a type `type',
   extract and copy its value into `valbuf'.  */

static void
m6809_extract_return_value (struct type *type, struct regcache *regcache,
			    void *valbuf)
{
  gdb_byte buf[M6809_REG_SIZE];

  regcache->raw_read (M6809_X_REGNUM, buf);
  switch (type->length ())
    {
    case 1:
      memcpy (valbuf, buf + 1, 1);
      break;

    case 2:
      memcpy (valbuf, buf, 2);
      break;

    default:
      error (_("bad size for return value"));
    }
}

static enum return_value_convention
m6809_return_value (struct gdbarch *gdbarch, struct value *function,
		    struct type *valtype, struct regcache *regcache,
		    gdb_byte *readbuf, const gdb_byte *writebuf)
{
  if (valtype->code () == TYPE_CODE_STRUCT
      || valtype->code () == TYPE_CODE_UNION
      || valtype->code () == TYPE_CODE_ARRAY
      || valtype->length () > 4)
    return RETURN_VALUE_STRUCT_CONVENTION;
  else
    {
      if (readbuf != NULL)
        m6809_extract_return_value (valtype, regcache, readbuf);
      if (writebuf != NULL)
        m6809_store_return_value (valtype, regcache, writebuf);
      return RETURN_VALUE_REGISTER_CONVENTION;
    }
}


// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

static struct gdbarch *
m6809_gdbarch_init (struct gdbarch_info info, struct gdbarch_list *arches)
{
  tdesc_arch_data_up tdesc_data;
  const struct target_desc *tdesc = info.target_desc;

  /* Check any target description for validity.  */
  if (!tdesc_has_registers (tdesc))
    {
      /* Default to HD6309, as old GDB patches and emulator versions assumed it
       * and filled in dummy values where not available.  */
      tdesc = tdesc_h6309;
    }

  if (tdesc_has_registers (tdesc))
    {
      const struct tdesc_feature *feature;
      int valid_p;

      feature = tdesc_find_feature (tdesc, "org.gnu.gdb.m6809.core");
      if (feature == NULL) {
        return NULL;
      }

      tdesc_data = tdesc_data_alloc ();

      valid_p = 1;

      for (unsigned i = 0; i < M6809_NUM_REGS; ++i) {
        valid_p &= tdesc_numbered_register (feature, tdesc_data.get (), i,
                                            m6809_reg_names[i]);
      }

      if (!valid_p)
        return NULL;
    }

  /* Need a new architecture.  Fill in a target specific vector.  */
  gdbarch *gdbarch
    = gdbarch_alloc (&info, gdbarch_tdep_up (new m6809_gdbarch_tdep));
  /* not actually used for anything:
  m6809_gdbarch_tdep *tdep = gdbarch_tdep<m6809_gdbarch_tdep> (gdbarch);
  */

  /* Integer types.  */
  set_gdbarch_short_bit (gdbarch, 2 * TARGET_CHAR_BIT);
  set_gdbarch_int_bit (gdbarch, 2 * TARGET_CHAR_BIT);
  set_gdbarch_long_bit (gdbarch, 4 * TARGET_CHAR_BIT);
  set_gdbarch_long_long_bit (gdbarch, 8 * TARGET_CHAR_BIT);
  set_gdbarch_ptr_bit (gdbarch, 2 * TARGET_CHAR_BIT);
  set_gdbarch_addr_bit (gdbarch, 16);

  /* Float types.  */
  set_gdbarch_float_bit (gdbarch, 4 * TARGET_CHAR_BIT);
  set_gdbarch_float_format (gdbarch, floatformats_ieee_single);
  set_gdbarch_double_bit (gdbarch, 4 * TARGET_CHAR_BIT);
  set_gdbarch_double_format (gdbarch, floatformats_ieee_single);
  set_gdbarch_long_double_bit (gdbarch, 8 * TARGET_CHAR_BIT);
  set_gdbarch_long_double_format (gdbarch, floatformats_ieee_single);

  /* Characters are unsigned.  */
  set_gdbarch_char_signed (gdbarch, 0);

  /* Register info (defaults).  */
  set_gdbarch_sp_regnum (gdbarch, M6809_S_REGNUM);
  set_gdbarch_pc_regnum (gdbarch, M6809_PC_REGNUM);
  set_gdbarch_num_regs (gdbarch, H6309_NUM_REGS);
  set_gdbarch_register_name (gdbarch, m6809_register_name);
  set_gdbarch_register_type (gdbarch, m6809_register_type);

  /* "Misc".  */
  set_gdbarch_return_value(gdbarch, m6809_return_value);
  set_gdbarch_skip_prologue (gdbarch, m6809_skip_prologue);
  set_gdbarch_inner_than (gdbarch, core_addr_lessthan);
  set_gdbarch_breakpoint_kind_from_pc (gdbarch, m6809_breakpoint::kind_from_pc);
  set_gdbarch_sw_breakpoint_from_kind (gdbarch, m6809_breakpoint::bp_from_kind);
  frame_unwind_append_unwinder (gdbarch, &m6809_frame_unwind);

  if (tdesc_data)
    tdesc_use_registers (gdbarch, tdesc, std::move (tdesc_data));

  return gdbarch;
}

/* -Wmissing-prototypes */
extern initialize_file_ftype _initialize_m6809_tdep;

void
_initialize_m6809_tdep ()
{
  gdbarch_register (bfd_arch_m6809, m6809_gdbarch_init);
  initialize_tdesc_m6809 ();
  initialize_tdesc_h6309 ();
}
