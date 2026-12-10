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

/* Modified shiranui.deco for LLVM-MC6809 DWARF frame unwinding support (2026).  */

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

// modify shiranui_deco
#define USE_LLVM_MC6809
#ifndef USE_LLVM_MC6809
#else
#include "dwarf2/frame.h"
#endif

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
  H6309_W_REGNUM,
  H6309_Q_REGNUM,
  H6309_NUM_REGS
};

// modify shiranui_deco: Pseudo-registers (D = A:B)
enum m6809_pseudo_regnum
{
  M6809_D_REGNUM = H6309_NUM_REGS,
  M6809_TOTAL_REGS
};

#define M6809_NUM_PSEUDO_REGS (M6809_TOTAL_REGS - H6309_NUM_REGS)

#define M6809_REG_SIZE  (2)

struct m6809_gdbarch_tdep : gdbarch_tdep_base
  {
  };

/* Register names.  */

static const char *const m6809_reg_names[] = {
  // MC6809 registers
  "cc", "a", "b", "dp", "x", "y", "u", "s", "pc",
  // HD6309 registers
  "md", "e", "f", "v", "w", "q",
  // Pseudo-registers
  "d"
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

// modify shiranui_deco
#ifndef USE_LLVM_MC6809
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
#else
/* Read pseudo-register D (composed of A:B in big-endian).  */

static enum register_status
m6809_pseudo_register_read (struct gdbarch *gdbarch, readable_regcache *regcache,
                            int regnum, gdb_byte *buf)
{
  if (regnum == gdbarch_num_regs (gdbarch))
    {
      enum register_status status;
      status = regcache->raw_read (M6809_A_REGNUM, buf);
      if (status != REG_VALID)
        return status;
      status = regcache->raw_read (M6809_B_REGNUM, buf + 1);
      return status;
    }
  return REG_UNAVAILABLE;
}

/* Write pseudo-register D (composed of A:B in big-endian).  */

static void
m6809_pseudo_register_write (struct gdbarch *gdbarch,
                             const frame_info_ptr &next_frame,
                             int regnum, gdb::array_view<const gdb_byte> buf)
{
  if (regnum == gdbarch_num_regs (gdbarch))
    {
      put_frame_register_bytes (next_frame, M6809_A_REGNUM, 0,
                                buf.slice (0, 1));
      put_frame_register_bytes (next_frame, M6809_B_REGNUM, 0,
                                buf.slice (1, 1));
    }
}

/* Map LLVM-MC6809 DWARF register numbers to GDB register numbers.  */

static int
m6809_dwarf2_reg_to_regnum (struct gdbarch *gdbarch, int regnum)
{
  switch (regnum)
    {
    case 0:
      return gdbarch_num_regs (gdbarch); /* Pseudo-register D */
    case 1:
      return M6809_X_REGNUM;
    case 2:
      return M6809_Y_REGNUM;
    case 3:
      return M6809_U_REGNUM;
    case 4:
      return M6809_S_REGNUM;
    case 5:
      return M6809_PC_REGNUM;
    case 8:
      return M6809_A_REGNUM;
    case 9:
      return M6809_B_REGNUM;
    case 10:
      return M6809_CC_REGNUM;
    case 11:
      return M6809_DP_REGNUM;
    default:
      return -1;
    }
}

/* 6809 prologue analysis (skip PSHS / LEAS frame setup).  */

static CORE_ADDR
m6809_skip_prologue (struct gdbarch *gdbarch, CORE_ADDR pc)
{
  CORE_ADDR func_addr, func_end;
  if (find_pc_partial_function (pc, NULL, &func_addr, &func_end))
    {
      CORE_ADDR sal_end = skip_prologue_using_sal (gdbarch, func_addr);
      if (sal_end != 0)
        return sal_end;
    }
  return pc;
}

// - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

struct m6809_frame_cache
{
  CORE_ADDR base;
  CORE_ADDR pc;
  trad_frame_saved_reg *saved_regs;
};

#ifndef USE_LLVM_MC6809
static struct m6809_frame_cache *
m6809_alloc_frame_cache (void)
{
  auto *cache = frame_obstack_zalloc<struct m6809_frame_cache> ();
  cache->saved_regs = trad_frame_alloc_saved_regs (frame_obstack_zalloc<trad_frame_saved_reg> (H6309_NUM_REGS));
  return cache;
}
#else
static struct m6809_frame_cache *
m6809_alloc_frame_cache (const frame_info_ptr &this_frame)
{
  auto *cache = FRAME_OBSTACK_ZALLOC (struct m6809_frame_cache);
  cache->saved_regs = trad_frame_alloc_saved_regs (this_frame);
  return cache;
}
#endif

static struct m6809_frame_cache *
m6809_frame_cache (const frame_info_ptr &this_frame, void **this_cache)
{
  if (*this_cache != NULL)
    return (struct m6809_frame_cache *) *this_cache;

#ifndef USE_LLVM_MC6809
  struct m6809_frame_cache *cache = m6809_alloc_frame_cache ();
#else
  struct m6809_frame_cache *cache = m6809_alloc_frame_cache (this_frame);
#endif
  *this_cache = cache;

  struct gdbarch *gdbarch = get_frame_arch (this_frame);
  enum bfd_endian byte_order = gdbarch_byte_order (gdbarch);

  cache->pc = get_frame_func (this_frame);
  CORE_ADDR current_pc = get_frame_pc (this_frame);
  CORE_ADDR sp = get_frame_register_unsigned (this_frame, M6809_S_REGNUM);

  int frame_offset = 0;
  int saved_u_offset = -1;

  /* Scan simple LLVM prologue: PSHS <mask> (0x34) and LEAS <imm>,S (0x32).  */
  CORE_ADDR scan = cache->pc;
  while (scan < current_pc && scan < cache->pc + 16)
    {
      gdb_byte op = read_memory_unsigned_integer (scan, 1, byte_order);
      if (op == 0x34) /* PSHS */
        {
          gdb_byte mask = read_memory_unsigned_integer (scan + 1, 1, byte_order);
          int pushed = 0;
          if (mask & 0x80) pushed += 2; /* PC */
          if (mask & 0x40)              /* U */
            {
              saved_u_offset = pushed;
              pushed += 2;
            }
          if (mask & 0x20) pushed += 2; /* Y */
          if (mask & 0x10) pushed += 2; /* X */
          if (mask & 0x08) pushed += 1; /* DP */
          if (mask & 0x04) pushed += 1; /* B */
          if (mask & 0x02) pushed += 1; /* A */
          if (mask & 0x01) pushed += 1; /* CC */
          frame_offset += pushed;
          scan += 2;
        }
      else if (op == 0x32) /* LEAS indexed */
        {
          gdb_byte post = read_memory_unsigned_integer (scan + 1, 1, byte_order);
          /* 5-bit offset with S base: 011nnnnn (0x60..0x7f) */
          if ((post & 0xe0) == 0x60)
            {
              int off5 = post & 0x1f;
              if (off5 & 0x10)
                off5 |= ~0x1f;
              frame_offset -= off5;
              scan += 2;
            }
          else if (post == 0xe8) /* 8-bit offset with S base */
            {
              int off8 = (int8_t) read_memory_unsigned_integer (scan + 2, 1, byte_order);
              frame_offset -= off8;
              scan += 3;
            }
          else
            break;
        }
      else
        break;
    }

  /* CFA is SP at function entry (pointing to 2-byte return PC).  */
  cache->base = (sp + frame_offset) & 0xffff;
  cache->saved_regs[M6809_PC_REGNUM].set_addr (cache->base);
  if (saved_u_offset >= 0)
    cache->saved_regs[M6809_U_REGNUM].set_addr ((sp + saved_u_offset) & 0xffff);
  cache->saved_regs[M6809_S_REGNUM].set_value ((cache->base + 2) & 0xffff);

  return cache;
}

static void
m6809_frame_this_id (const frame_info_ptr &this_frame,
                     void **this_prologue_cache, struct frame_id *this_id)
{
  struct m6809_frame_cache *cache = m6809_frame_cache (this_frame, this_prologue_cache);
  if (cache->base == 0 || cache->pc == 0)
    *this_id = outer_frame_id;
  else
    *this_id = frame_id_build (cache->base, cache->pc);
}

static struct value *
m6809_frame_prev_register (const frame_info_ptr &this_frame,
                           void **this_prologue_cache, int regnum)
{
  struct m6809_frame_cache *cache = m6809_frame_cache (this_frame, this_prologue_cache);
  return trad_frame_get_prev_register (this_frame, cache->saved_regs, regnum);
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

#endif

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

static const char *
m6809_pseudo_register_name (struct gdbarch *gdbarch, int reg_nr)
{
  if (reg_nr == gdbarch_num_regs (gdbarch))
    return "d";
  return NULL;
}

static struct type *
m6809_pseudo_register_type (struct gdbarch *gdbarch, int reg_nr)
{
  if (reg_nr == gdbarch_num_regs (gdbarch))
    return builtin_type (gdbarch)->builtin_uint16;
  return builtin_type (gdbarch)->builtin_void;
}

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
#ifndef USE_LLVM_MC6809
#else
  set_gdbarch_num_pseudo_regs (gdbarch, M6809_NUM_PSEUDO_REGS);             // add pseudo register num 
  set_gdbarch_pseudo_register_read (gdbarch, m6809_pseudo_register_read);   // add pseudo register read
  set_gdbarch_pseudo_register_write (gdbarch, m6809_pseudo_register_write); // add pseudo register write
  set_gdbarch_dwarf2_reg_to_regnum (gdbarch, m6809_dwarf2_reg_to_regnum);
  dwarf2_append_unwinders (gdbarch);
  frame_unwind_append_unwinder (gdbarch, &m6809_frame_unwind);
#endif
  frame_unwind_append_unwinder (gdbarch, &m6809_frame_unwind);

  if (tdesc_data)
    {
      set_tdesc_pseudo_register_name (gdbarch, m6809_pseudo_register_name);
      set_tdesc_pseudo_register_type (gdbarch, m6809_pseudo_register_type);
      tdesc_use_registers (gdbarch, tdesc, std::move (tdesc_data));
    }

  return gdbarch;
}

INIT_GDB_FILE (m6809_tdep)
{
  gdbarch_register (bfd_arch_m6809, m6809_gdbarch_init);
  initialize_tdesc_m6809 ();
  initialize_tdesc_h6309 ();
}
