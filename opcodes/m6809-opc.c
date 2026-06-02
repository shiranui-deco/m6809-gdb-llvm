/* m6809-opc.c -- Motorola 6809 opcode list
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
   along with this file; see the file COPYING.  If not, write to the
   Free Software Foundation, 51 Franklin Street - Fifth Floor, Boston,
   MA 02110-1301, USA.  */

#include <stdio.h>

#include "ansidecl.h"
#include "opcode/m6809.h"

#define TABLE_SIZE(X)   (sizeof(X) / sizeof(X[0]))

/* Shorter macros to use in opcode table.  */

#define FMT_PAGE2       M6809_FMT_PAGE2
#define FMT_PAGE3       M6809_FMT_PAGE3

#define FMT_INHERENT    M6809_FMT_INHERENT
#define FMT_DIRECT      M6809_FMT_DIRECT
#define FMT_IMM8        M6809_FMT_IMMEDIATE8
#define FMT_IMM16       M6809_FMT_IMMEDIATE16
#define FMT_IMM32       M6809_FMT_IMMEDIATE32
#define FMT_IND         M6809_FMT_INDEXED
#define FMT_EXT         M6809_FMT_EXTENDED
#define FMT_REL8        M6809_FMT_RELATIVE8
#define FMT_REL16       M6809_FMT_RELATIVE16
#define FMT_REG_PAIR    M6809_FMT_REG_PAIR
#define FMT_STACK_S     M6809_FMT_STACK_S
#define FMT_STACK_U     M6809_FMT_STACK_U
#define FMT_RBIT_MBIT   M6809_FMT_RBIT_MBIT
#define FMT_TFM         M6809_FMT_TFM
#define FMT_INVALID     M6809_FMT_INVALID

#define FMT_REG_MEM     M6809_FMT_REG_MEM

const struct m6809_opcode m6809_opcodes[] = {

  {"neg", FMT_DIRECT, 0x00},
  {"com", FMT_DIRECT, 0x03},
  {"lsr", FMT_DIRECT, 0x04},
  {"ror", FMT_DIRECT, 0x06},
  {"asr", FMT_DIRECT, 0x07},
  {"lsl", FMT_DIRECT, 0x08},
  {"rol", FMT_DIRECT, 0x09},
  {"dec", FMT_DIRECT, 0x0a},
  {"inc", FMT_DIRECT, 0x0c},
  {"tst", FMT_DIRECT, 0x0d},
  {"jmp", FMT_DIRECT, 0x0e},
  {"clr", FMT_DIRECT, 0x0f},

  {"nop", FMT_INHERENT, 0x12},
  {"sync", FMT_INHERENT, 0x13},
  {"lbra", FMT_REL16, 0x16},
  {"lbsr", FMT_REL16, 0x17},
  {"daa", FMT_INHERENT, 0x19},
  {"orcc", FMT_IMM8, 0x1a},
  {"andcc", FMT_IMM8, 0x1c},
  {"sex", FMT_INHERENT, 0x1d},
  {"exg", FMT_REG_PAIR, 0x1e},
  {"tfr", FMT_REG_PAIR, 0x1f},

  {"bra", FMT_REL8, 0x20},
  {"brn", FMT_REL8, 0x21},
  {"bhi", FMT_REL8, 0x22},
  {"bls", FMT_REL8, 0x23},
  {"bcc", FMT_REL8, 0x24},
  {"bcs", FMT_REL8, 0x25},
  {"bne", FMT_REL8, 0x26},
  {"beq", FMT_REL8, 0x27},
  {"bvc", FMT_REL8, 0x28},
  {"bvs", FMT_REL8, 0x29},
  {"bpl", FMT_REL8, 0x2a},
  {"bmi", FMT_REL8, 0x2b},
  {"bge", FMT_REL8, 0x2c},
  {"blt", FMT_REL8, 0x2d},
  {"bgt", FMT_REL8, 0x2e},
  {"ble", FMT_REL8, 0x2f},

  {"leax", FMT_IND, 0x30},
  {"leay", FMT_IND, 0x31},
  {"leas", FMT_IND, 0x32},
  {"leau", FMT_IND, 0x33},
  {"pshs", FMT_STACK_S, 0x34},
  {"puls", FMT_STACK_S, 0x35},
  {"pshu", FMT_STACK_U, 0x36},
  {"pulu", FMT_STACK_U, 0x37},
  {"rts", FMT_INHERENT, 0x39},
  {"abx", FMT_INHERENT, 0x3a},
  {"rti", FMT_INHERENT, 0x3b},
  {"cwai", FMT_IMM8, 0x3c},
  {"mul", FMT_INHERENT, 0x3d},
  {"swi", FMT_INHERENT, 0x3f},

  {"nega", FMT_INHERENT, 0x40},
  {"coma", FMT_INHERENT, 0x43},
  {"lsra", FMT_INHERENT, 0x44},
  {"rora", FMT_INHERENT, 0x46},
  {"asra", FMT_INHERENT, 0x47},
  {"lsla", FMT_INHERENT, 0x48},
  {"rola", FMT_INHERENT, 0x49},
  {"deca", FMT_INHERENT, 0x4a},
  {"inca", FMT_INHERENT, 0x4c},
  {"tsta", FMT_INHERENT, 0x4d},
  {"clra", FMT_INHERENT, 0x4f},

  {"negb", FMT_INHERENT, 0x50},
  {"comb", FMT_INHERENT, 0x53},
  {"lsrb", FMT_INHERENT, 0x54},
  {"rorb", FMT_INHERENT, 0x56},
  {"asrb", FMT_INHERENT, 0x57},
  {"lslb", FMT_INHERENT, 0x58},
  {"rolb", FMT_INHERENT, 0x59},
  {"decb", FMT_INHERENT, 0x5a},
  {"incb", FMT_INHERENT, 0x5c},
  {"tstb", FMT_INHERENT, 0x5d},
  {"clrb", FMT_INHERENT, 0x5f},

  {"neg", FMT_IND, 0x60},
  {"com", FMT_IND, 0x63},
  {"lsr", FMT_IND, 0x64},
  {"ror", FMT_IND, 0x66},
  {"asr", FMT_IND, 0x67},
  {"lsl", FMT_IND, 0x68},
  {"rol", FMT_IND, 0x69},
  {"dec", FMT_IND, 0x6a},
  {"inc", FMT_IND, 0x6c},
  {"tst", FMT_IND, 0x6d},
  {"jmp", FMT_IND, 0x6e},
  {"clr", FMT_IND, 0x6f},

  {"neg", FMT_EXT, 0x70},
  {"com", FMT_EXT, 0x73},
  {"lsr", FMT_EXT, 0x74},
  {"ror", FMT_EXT, 0x76},
  {"asr", FMT_EXT, 0x77},
  {"lsl", FMT_EXT, 0x78},
  {"rol", FMT_EXT, 0x79},
  {"dec", FMT_EXT, 0x7a},
  {"inc", FMT_EXT, 0x7c},
  {"tst", FMT_EXT, 0x7d},
  {"jmp", FMT_EXT, 0x7e},
  {"clr", FMT_EXT, 0x7f},

  {"suba", FMT_IMM8, 0x80},
  {"cmpa", FMT_IMM8, 0x81},
  {"sbca", FMT_IMM8, 0x82},
  {"subd", FMT_IMM16, 0x83},
  {"anda", FMT_IMM8, 0x84},
  {"bita", FMT_IMM8, 0x85},
  {"lda", FMT_IMM8, 0x86},
  {"eora", FMT_IMM8, 0x88},
  {"adca", FMT_IMM8, 0x89},
  {"ora", FMT_IMM8, 0x8a},
  {"adda", FMT_IMM8, 0x8b},
  {"cmpx", FMT_IMM16, 0x8c},
  {"bsr", FMT_REL8, 0x8d},
  {"ldx", FMT_IMM16, 0x8e},

  {"suba", FMT_DIRECT, 0x90},
  {"cmpa", FMT_DIRECT, 0x91},
  {"sbca", FMT_DIRECT, 0x92},
  {"subd", FMT_DIRECT, 0x93},
  {"anda", FMT_DIRECT, 0x94},
  {"bita", FMT_DIRECT, 0x95},
  {"lda", FMT_DIRECT, 0x96},
  {"sta", FMT_DIRECT, 0x97},
  {"eora", FMT_DIRECT, 0x98},
  {"adca", FMT_DIRECT, 0x99},
  {"ora", FMT_DIRECT, 0x9a},
  {"adda", FMT_DIRECT, 0x9b},
  {"cmpx", FMT_DIRECT, 0x9c},
  {"jsr", FMT_DIRECT, 0x9d},
  {"ldx", FMT_DIRECT, 0x9e},
  {"stx", FMT_DIRECT, 0x9f},

  {"suba", FMT_IND, 0xa0},
  {"cmpa", FMT_IND, 0xa1},
  {"sbca", FMT_IND, 0xa2},
  {"subd", FMT_IND, 0xa3},
  {"anda", FMT_IND, 0xa4},
  {"bita", FMT_IND, 0xa5},
  {"lda", FMT_IND, 0xa6},
  {"sta", FMT_IND, 0xa7},
  {"eora", FMT_IND, 0xa8},
  {"adca", FMT_IND, 0xa9},
  {"ora", FMT_IND, 0xaa},
  {"adda", FMT_IND, 0xab},
  {"cmpx", FMT_IND, 0xac},
  {"jsr", FMT_IND, 0xad},
  {"ldx", FMT_IND, 0xae},
  {"stx", FMT_IND, 0xaf},

  {"suba", FMT_EXT, 0xb0},
  {"cmpa", FMT_EXT, 0xb1},
  {"sbca", FMT_EXT, 0xb2},
  {"subd", FMT_EXT, 0xb3},
  {"anda", FMT_EXT, 0xb4},
  {"bita", FMT_EXT, 0xb5},
  {"lda", FMT_EXT, 0xb6},
  {"sta", FMT_EXT, 0xb7},
  {"eora", FMT_EXT, 0xb8},
  {"adca", FMT_EXT, 0xb9},
  {"ora", FMT_EXT, 0xba},
  {"adda", FMT_EXT, 0xbb},
  {"cmpx", FMT_EXT, 0xbc},
  {"jsr", FMT_EXT, 0xbd},
  {"ldx", FMT_EXT, 0xbe},
  {"stx", FMT_EXT, 0xbf},

  {"subb", FMT_IMM8, 0xc0},
  {"cmpb", FMT_IMM8, 0xc1},
  {"sbcb", FMT_IMM8, 0xc2},
  {"addd", FMT_IMM16, 0xc3},
  {"andb", FMT_IMM8, 0xc4},
  {"bitb", FMT_IMM8, 0xc5},
  {"ldb", FMT_IMM8, 0xc6},
  {"eorb", FMT_IMM8, 0xc8},
  {"adcb", FMT_IMM8, 0xc9},
  {"orb", FMT_IMM8, 0xca},
  {"addb", FMT_IMM8, 0xcb},
  {"ldd", FMT_IMM16, 0xcc},
  {"ldu", FMT_IMM16, 0xce},

  {"subb", FMT_DIRECT, 0xd0},
  {"cmpb", FMT_DIRECT, 0xd1},
  {"sbcb", FMT_DIRECT, 0xd2},
  {"addd", FMT_DIRECT, 0xd3},
  {"andb", FMT_DIRECT, 0xd4},
  {"bitb", FMT_DIRECT, 0xd5},
  {"ldb", FMT_DIRECT, 0xd6},
  {"stb", FMT_DIRECT, 0xd7},
  {"eorb", FMT_DIRECT, 0xd8},
  {"adcb", FMT_DIRECT, 0xd9},
  {"orb", FMT_DIRECT, 0xda},
  {"addb", FMT_DIRECT, 0xdb},
  {"ldd", FMT_DIRECT, 0xdc},
  {"std", FMT_DIRECT, 0xdd},
  {"ldu", FMT_DIRECT, 0xde},
  {"stu", FMT_DIRECT, 0xdf},

  {"subb", FMT_IND, 0xe0},
  {"cmpb", FMT_IND, 0xe1},
  {"sbcb", FMT_IND, 0xe2},
  {"addd", FMT_IND, 0xe3},
  {"andb", FMT_IND, 0xe4},
  {"bitb", FMT_IND, 0xe5},
  {"ldb", FMT_IND, 0xe6},
  {"stb", FMT_IND, 0xe7},
  {"eorb", FMT_IND, 0xe8},
  {"adcb", FMT_IND, 0xe9},
  {"orb", FMT_IND, 0xea},
  {"addb", FMT_IND, 0xeb},
  {"ldd", FMT_IND, 0xec},
  {"std", FMT_IND, 0xed},
  {"ldu", FMT_IND, 0xee},
  {"stu", FMT_IND, 0xef},

  {"subb", FMT_EXT, 0xf0},
  {"cmpb", FMT_EXT, 0xf1},
  {"sbcb", FMT_EXT, 0xf2},
  {"addd", FMT_EXT, 0xf3},
  {"andb", FMT_EXT, 0xf4},
  {"bitb", FMT_EXT, 0xf5},
  {"ldb", FMT_EXT, 0xf6},
  {"stb", FMT_EXT, 0xf7},
  {"eorb", FMT_EXT, 0xf8},
  {"adcb", FMT_EXT, 0xf9},
  {"orb", FMT_EXT, 0xfa},
  {"addb", FMT_EXT, 0xfb},
  {"ldd", FMT_EXT, 0xfc},
  {"std", FMT_EXT, 0xfd},
  {"ldu", FMT_EXT, 0xfe},
  {"stu", FMT_EXT, 0xff},

  {"lbra", FMT_PAGE2 | FMT_REL16, 0x20},
  {"lbrn", FMT_PAGE2 | FMT_REL16, 0x21},
  {"lbhi", FMT_PAGE2 | FMT_REL16, 0x22},
  {"lbls", FMT_PAGE2 | FMT_REL16, 0x23},
  {"lbcc", FMT_PAGE2 | FMT_REL16, 0x24},
  {"lbcs", FMT_PAGE2 | FMT_REL16, 0x25},
  {"lbne", FMT_PAGE2 | FMT_REL16, 0x26},
  {"lbeq", FMT_PAGE2 | FMT_REL16, 0x27},
  {"lbvc", FMT_PAGE2 | FMT_REL16, 0x28},
  {"lbvs", FMT_PAGE2 | FMT_REL16, 0x29},
  {"lbpl", FMT_PAGE2 | FMT_REL16, 0x2a},
  {"lbmi", FMT_PAGE2 | FMT_REL16, 0x2b},
  {"lbge", FMT_PAGE2 | FMT_REL16, 0x2c},
  {"lblt", FMT_PAGE2 | FMT_REL16, 0x2d},
  {"lbgt", FMT_PAGE2 | FMT_REL16, 0x2e},
  {"lble", FMT_PAGE2 | FMT_REL16, 0x2f},

  {"swi2", FMT_PAGE2 | FMT_INHERENT, 0x3f},

  {"cmpd", FMT_PAGE2 | FMT_IMM16, 0x83},
  {"cmpy", FMT_PAGE2 | FMT_IMM16, 0x8c},
  {"ldy", FMT_PAGE2 | FMT_IMM16, 0x8e},

  {"cmpd", FMT_PAGE2 | FMT_DIRECT, 0x93},
  {"cmpy", FMT_PAGE2 | FMT_DIRECT, 0x9c},
  {"ldy", FMT_PAGE2 | FMT_DIRECT, 0x9e},
  {"sty", FMT_PAGE2 | FMT_DIRECT, 0x9f},

  {"cmpd", FMT_PAGE2 | FMT_IND, 0xa3},
  {"cmpy", FMT_PAGE2 | FMT_IND, 0xac},
  {"ldy", FMT_PAGE2 | FMT_IND, 0xae},
  {"sty", FMT_PAGE2 | FMT_IND, 0xaf},

  {"cmpd", FMT_PAGE2 | FMT_EXT, 0xb3},
  {"cmpy", FMT_PAGE2 | FMT_EXT, 0xbc},
  {"ldy", FMT_PAGE2 | FMT_EXT, 0xbe},
  {"sty", FMT_PAGE2 | FMT_EXT, 0xbf},

  {"lds", FMT_PAGE2 | FMT_IMM16, 0xce},
  {"lds", FMT_PAGE2 | FMT_DIRECT, 0xde},
  {"sts", FMT_PAGE2 | FMT_DIRECT, 0xdf},
  {"lds", FMT_PAGE2 | FMT_IND, 0xee},
  {"sts", FMT_PAGE2 | FMT_IND, 0xef},
  {"lds", FMT_PAGE2 | FMT_EXT, 0xfe},
  {"sts", FMT_PAGE2 | FMT_EXT, 0xff},

  {"swi3", FMT_PAGE3 | FMT_INHERENT, 0x3f},

  {"cmpu", FMT_PAGE3 | FMT_IMM16, 0x83},
  {"cmps", FMT_PAGE3 | FMT_IMM16, 0x8c},

  {"cmpu", FMT_PAGE3 | FMT_DIRECT, 0x93},
  {"cmps", FMT_PAGE3 | FMT_DIRECT, 0x9c},

  {"cmpu", FMT_PAGE3 | FMT_IND, 0xa3},
  {"cmps", FMT_PAGE3 | FMT_IND, 0xac},

  {"cmpu", FMT_PAGE3 | FMT_EXT, 0xb3},
  {"cmps", FMT_PAGE3 | FMT_EXT, 0xbc},

};

const size_t m6809_num_opcodes = TABLE_SIZE (m6809_opcodes);

const struct m6809_opcode h6309_opcodes[] = {
  {"oim", FMT_REG_MEM | FMT_DIRECT, 0x01},
  {"aim", FMT_REG_MEM | FMT_DIRECT, 0x02},
  {"eim", FMT_REG_MEM | FMT_DIRECT, 0x05},
  {"tim", FMT_REG_MEM | FMT_DIRECT, 0x0b},

  {"sexw", FMT_INHERENT, 0x14},

  {"oim", FMT_REG_MEM | FMT_IND, 0x61},
  {"aim", FMT_REG_MEM | FMT_IND, 0x62},
  {"eim", FMT_REG_MEM | FMT_IND, 0x65},
  {"tim", FMT_REG_MEM | FMT_IND, 0x6b},

  {"oim", FMT_REG_MEM | FMT_EXT, 0x71},
  {"aim", FMT_REG_MEM | FMT_EXT, 0x72},
  {"eim", FMT_REG_MEM | FMT_EXT, 0x75},
  {"tim", FMT_REG_MEM | FMT_EXT, 0x7b},

  {"ldq", FMT_IMM32, 0xcd},

  {"addr", FMT_PAGE2 | FMT_REG_PAIR, 0x30},
  {"adcr", FMT_PAGE2 | FMT_REG_PAIR, 0x31},
  {"subr", FMT_PAGE2 | FMT_REG_PAIR, 0x32},
  {"sbcr", FMT_PAGE2 | FMT_REG_PAIR, 0x33},
  {"andr", FMT_PAGE2 | FMT_REG_PAIR, 0x34},
  {"orr", FMT_PAGE2 | FMT_REG_PAIR, 0x35},
  {"eorr", FMT_PAGE2 | FMT_REG_PAIR, 0x36},
  {"cmpr", FMT_PAGE2 | FMT_REG_PAIR, 0x37},
  {"pshsw", FMT_PAGE2 | FMT_INHERENT, 0x38},
  {"pulsw", FMT_PAGE2 | FMT_INHERENT, 0x39},
  {"pshuw", FMT_PAGE2 | FMT_INHERENT, 0x3a},
  {"puluw", FMT_PAGE2 | FMT_INHERENT, 0x3b},

  {"negd", FMT_PAGE2 | FMT_INHERENT, 0x40},
  {"comd", FMT_PAGE2 | FMT_INHERENT, 0x43},
  {"lsrd", FMT_PAGE2 | FMT_INHERENT, 0x44},
  {"rord", FMT_PAGE2 | FMT_INHERENT, 0x46},
  {"asrd", FMT_PAGE2 | FMT_INHERENT, 0x47},
  {"lsld", FMT_PAGE2 | FMT_INHERENT, 0x48},
  {"rold", FMT_PAGE2 | FMT_INHERENT, 0x49},
  {"decd", FMT_PAGE2 | FMT_INHERENT, 0x4a},
  {"incd", FMT_PAGE2 | FMT_INHERENT, 0x4c},
  {"tstd", FMT_PAGE2 | FMT_INHERENT, 0x4d},
  {"clrd", FMT_PAGE2 | FMT_INHERENT, 0x4f},

  {"comw", FMT_PAGE2 | FMT_INHERENT, 0x53},
  {"lsrw", FMT_PAGE2 | FMT_INHERENT, 0x54},
  {"rorw", FMT_PAGE2 | FMT_INHERENT, 0x56},
  {"rolw", FMT_PAGE2 | FMT_INHERENT, 0x59},
  {"decw", FMT_PAGE2 | FMT_INHERENT, 0x5a},
  {"incw", FMT_PAGE2 | FMT_INHERENT, 0x5c},
  {"tstw", FMT_PAGE2 | FMT_INHERENT, 0x5d},
  {"clrw", FMT_PAGE2 | FMT_INHERENT, 0x5f},

  {"subw", FMT_PAGE2 | FMT_IMM16, 0x80},
  {"cmpw", FMT_PAGE2 | FMT_IMM16, 0x81},
  {"sbcd", FMT_PAGE2 | FMT_IMM16, 0x82},
  {"andd", FMT_PAGE2 | FMT_IMM16, 0x84},
  {"bitd", FMT_PAGE2 | FMT_IMM16, 0x85},
  {"ldw", FMT_PAGE2 | FMT_IMM16, 0x86},
  {"eord", FMT_PAGE2 | FMT_IMM16, 0x88},
  {"adcd", FMT_PAGE2 | FMT_IMM16, 0x89},
  {"ord", FMT_PAGE2 | FMT_IMM16, 0x8a},
  {"addw", FMT_PAGE2 | FMT_IMM16, 0x8b},

  {"cmpw", FMT_PAGE2 | FMT_DIRECT, 0x91},
  {"sbcd", FMT_PAGE2 | FMT_DIRECT, 0x92},
  {"andd", FMT_PAGE2 | FMT_DIRECT, 0x94},
  {"bitd", FMT_PAGE2 | FMT_DIRECT, 0x95},
  {"ldw", FMT_PAGE2 | FMT_DIRECT, 0x96},
  {"stw", FMT_PAGE2 | FMT_DIRECT, 0x97},
  {"eord", FMT_PAGE2 | FMT_DIRECT, 0x98},
  {"adcd", FMT_PAGE2 | FMT_DIRECT, 0x99},
  {"ord", FMT_PAGE2 | FMT_DIRECT, 0x9a},
  {"addw", FMT_PAGE2 | FMT_DIRECT, 0x9b},

  {"cmpw", FMT_PAGE2 | FMT_IND, 0xa1},
  {"sbcd", FMT_PAGE2 | FMT_IND, 0xa2},
  {"andd", FMT_PAGE2 | FMT_IND, 0xa4},
  {"bitd", FMT_PAGE2 | FMT_IND, 0xa5},
  {"ldw", FMT_PAGE2 | FMT_IND, 0xa6},
  {"eord", FMT_PAGE2 | FMT_IND, 0xa8},
  {"adcd", FMT_PAGE2 | FMT_IND, 0xa9},
  {"ord", FMT_PAGE2 | FMT_IND, 0xaa},
  {"addw", FMT_PAGE2 | FMT_IND, 0xab},

  {"cmpw", FMT_PAGE2 | FMT_EXT, 0xb1},
  {"sbcd", FMT_PAGE2 | FMT_EXT, 0xb2},
  {"andd", FMT_PAGE2 | FMT_EXT, 0xb4},
  {"bitd", FMT_PAGE2 | FMT_EXT, 0xb5},
  {"ldw", FMT_PAGE2 | FMT_EXT, 0xb6},
  {"eord", FMT_PAGE2 | FMT_EXT, 0xb8},
  {"adcd", FMT_PAGE2 | FMT_EXT, 0xb9},
  {"ord", FMT_PAGE2 | FMT_EXT, 0xba},
  {"addw", FMT_PAGE2 | FMT_EXT, 0xbb},

  {"ldq", FMT_PAGE2 | FMT_DIRECT, 0xdc},
  {"stq", FMT_PAGE2 | FMT_DIRECT, 0xdd},

  {"ldq", FMT_PAGE2 | FMT_IND, 0xec},
  {"stq", FMT_PAGE2 | FMT_IND, 0xed},

  {"ldq", FMT_PAGE2 | FMT_EXT, 0xfc},
  {"stq", FMT_PAGE2 | FMT_EXT, 0xfd},

  {"band", FMT_PAGE3 | FMT_RBIT_MBIT, 0x30},
  {"biand", FMT_PAGE3 | FMT_RBIT_MBIT, 0x31},
  {"bor", FMT_PAGE3 | FMT_RBIT_MBIT, 0x32},
  {"bior", FMT_PAGE3 | FMT_RBIT_MBIT, 0x33},
  {"beor", FMT_PAGE3 | FMT_RBIT_MBIT, 0x34},
  {"bieor", FMT_PAGE3 | FMT_RBIT_MBIT, 0x35},
  {"ldbt", FMT_PAGE3 | FMT_RBIT_MBIT, 0x36},
  {"stbt", FMT_PAGE3 | FMT_RBIT_MBIT, 0x37},
  {"tfm", FMT_PAGE3 | FMT_TFM, 0x38},  // opcode guides format
  {"tfm", FMT_PAGE3 | FMT_TFM, 0x39},  // opcode guides format
  {"tfm", FMT_PAGE3 | FMT_TFM, 0x3a},  // opcode guides format
  {"tfm", FMT_PAGE3 | FMT_TFM, 0x3b},  // opcode guides format
  {"bitmd", FMT_PAGE3 | FMT_IMM8, 0x3c},
  {"ldmd", FMT_PAGE3 | FMT_IMM8, 0x3d},

  {"come", FMT_PAGE3 | FMT_INHERENT, 0x43},
  {"dece", FMT_PAGE3 | FMT_INHERENT, 0x4a},
  {"ince", FMT_PAGE3 | FMT_INHERENT, 0x4c},
  {"tste", FMT_PAGE3 | FMT_INHERENT, 0x4d},
  {"clre", FMT_PAGE3 | FMT_INHERENT, 0x4f},

  {"comf", FMT_PAGE3 | FMT_INHERENT, 0x53},
  {"decf", FMT_PAGE3 | FMT_INHERENT, 0x5a},
  {"incf", FMT_PAGE3 | FMT_INHERENT, 0x5c},
  {"tstf", FMT_PAGE3 | FMT_INHERENT, 0x5d},
  {"clrf", FMT_PAGE3 | FMT_INHERENT, 0x5f},

  {"sube", FMT_PAGE3 | FMT_IMM8, 0x80},
  {"cmpe", FMT_PAGE3 | FMT_IMM8, 0x81},
  {"lde", FMT_PAGE3 | FMT_IMM8, 0x86},
  {"adde", FMT_PAGE3 | FMT_IMM8, 0x8b},
  {"divd", FMT_PAGE3 | FMT_IMM8, 0x8d},
  {"divq", FMT_PAGE3 | FMT_IMM16, 0x8e},
  {"muld", FMT_PAGE3 | FMT_IMM16, 0x8f},

  {"sube", FMT_PAGE3 | FMT_DIRECT, 0x90},
  {"cmpe", FMT_PAGE3 | FMT_DIRECT, 0x91},
  {"lde", FMT_PAGE3 | FMT_DIRECT, 0x96},
  {"ste", FMT_PAGE3 | FMT_DIRECT, 0x97},
  {"adde", FMT_PAGE3 | FMT_DIRECT, 0x9b},
  {"divd", FMT_PAGE3 | FMT_DIRECT, 0x9d},
  {"divq", FMT_PAGE3 | FMT_DIRECT, 0x9e},
  {"muld", FMT_PAGE3 | FMT_DIRECT, 0x9f},

  {"sube", FMT_PAGE3 | FMT_IND, 0xa0},
  {"cmpe", FMT_PAGE3 | FMT_IND, 0xa1},
  {"lde", FMT_PAGE3 | FMT_IND, 0xa6},
  {"ste", FMT_PAGE3 | FMT_IND, 0xa7},
  {"adde", FMT_PAGE3 | FMT_IND, 0xab},
  {"divd", FMT_PAGE3 | FMT_IND, 0xad},
  {"divq", FMT_PAGE3 | FMT_IND, 0xae},
  {"muld", FMT_PAGE3 | FMT_IND, 0xaf},

  {"sube", FMT_PAGE3 | FMT_EXT, 0xb0},
  {"cmpe", FMT_PAGE3 | FMT_EXT, 0xb1},
  {"lde", FMT_PAGE3 | FMT_EXT, 0xb6},
  {"ste", FMT_PAGE3 | FMT_EXT, 0xb7},
  {"adde", FMT_PAGE3 | FMT_EXT, 0xbb},
  {"divd", FMT_PAGE3 | FMT_EXT, 0xbd},
  {"divq", FMT_PAGE3 | FMT_EXT, 0xbe},
  {"muld", FMT_PAGE3 | FMT_EXT, 0xbf},

  {"subf", FMT_PAGE3 | FMT_IMM8, 0xc0},
  {"cmpf", FMT_PAGE3 | FMT_IMM8, 0xc1},
  {"ldf", FMT_PAGE3 | FMT_IMM8, 0xc6},
  {"addf", FMT_PAGE3 | FMT_IMM8, 0xcb},

  {"subf", FMT_PAGE3 | FMT_DIRECT, 0xd0},
  {"cmpf", FMT_PAGE3 | FMT_DIRECT, 0xd1},
  {"ldf", FMT_PAGE3 | FMT_DIRECT, 0xd6},
  {"stf", FMT_PAGE3 | FMT_DIRECT, 0xd7},
  {"addf", FMT_PAGE3 | FMT_DIRECT, 0xdb},

  {"subf", FMT_PAGE3 | FMT_IND, 0xe0},
  {"cmpf", FMT_PAGE3 | FMT_IND, 0xe1},
  {"ldf", FMT_PAGE3 | FMT_IND, 0xe6},
  {"stf", FMT_PAGE3 | FMT_IND, 0xe7},
  {"addf", FMT_PAGE3 | FMT_IND, 0xeb},

  {"subf", FMT_PAGE3 | FMT_EXT, 0xf0},
  {"cmpf", FMT_PAGE3 | FMT_EXT, 0xf1},
  {"ldf", FMT_PAGE3 | FMT_EXT, 0xf6},
  {"stf", FMT_PAGE3 | FMT_EXT, 0xf7},
  {"addf", FMT_PAGE3 | FMT_EXT, 0xfb},

};

const size_t h6309_num_opcodes = TABLE_SIZE (h6309_opcodes);
