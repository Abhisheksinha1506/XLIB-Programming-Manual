/*
 * r2k (roomaji to kanji) Copyright (C) 1993 John Flanagan
 *
 * Version history:
 * 0.5:  First beta version.
 * 0.6:  Added WA -> ha.
 * 0.7:  Added fu -> hu
 *       Added tsu -> tu
 *       Added n<space> -> N
 *       Added ja-> zya, ji->zi, ju -> zyu, jo->zyo
 *       Added chi -> ti, cha -> tya, chu -> tyu, cho -> tyo
 *       Added <space>wa<space> -> ha
 *       Added <space>o<space> -> wo
 *       Changed:  O -> o, not wo
 *       Changed: WA -> wa instead of ha
 *       Added E -> e, <space>e<space> -> he
 *       Added /a, /i, /u, /e, /o, /tu, /ya, /yo, /yu, /wa, 
 *             (/ka, /ke in kata mode) to force lower-case equivalents.
 *             // to get punctuation slash.
 *       Dropped katakana Innovative Combinations
 *
 * TBD:  Add \n (number mode) 12345... -> kanji.
 *       Rewrite parser to be more general-purpose, 
 *               to allow personalized mappings.
 *       Add [, ], (, ), {, }, <, >, other punctuation
 *
 * To compile (on unix):
 * 
 *   cc -o r2k r2k.c
 *
 * John Flanagan
 * johnf@uhheph.phys.hawaii.edu
 * U. of Hawaii, Dept. of Physics & Astro.
 * 2505 Correa Rd., Honolulu, HI 96822
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#include "r2k.h"

/* 
 * Globals.
 * Note:  table initialization routines depend on these
 * tables being zero-filled from the beginning.  
 * If these arrays are moved somewhere local and made non-static, 
 * uncomment the null-filling loops in init_*_tab().
 */
static KanaTab hira_tab;
static KanaTab kata_tab;
static KanaIndexTab kana_index_tab;


int
init_r2k_stat(stat)
R2KStat *stat;
{
  int i;

  if (!stat) return OOPS;

  stat->mode         = DEFAULT_MODE;
  stat->pre_set_mode = DEFAULT_MODE;
  stat->pre_hex_mode = DEFAULT_MODE;

  for(i = 0; i < STRSIZE; i++)
    stat->strbuf[i] = 0x00;

  return OK;
}


int 
init_kana_index_tab(tab)
KanaIndexTab tab;
{
  if (!tab)
    return OOPS;

  tab[' '] = KTspace;
  tab['a'] = KTa;
  tab['A'] = KTA;
  tab['i'] = KTi;
  tab['u'] = KTu;
  tab['e'] = KTe;
  tab['E'] = KTE;
  tab['o'] = KTo;
  tab['O'] = KTO;
  tab['y'] = KTy;
  tab['k'] = KTk;
  tab['g'] = KTg;
  tab['s'] = KTs;
  tab['z'] = KTz;
  tab['j'] = KTj;
  tab['t'] = KTt;
  tab['d'] = KTd;
  tab['n'] = KTn;
  tab['h'] = KTh;
  tab['b'] = KTb;
  tab['p'] = KTp;
  tab['m'] = KTm;
  tab['r'] = KTr;
  tab['w'] = KTw;
  tab['W'] = KTW;
  tab['_'] = KT_;
  tab['N'] = KTN;
  tab['f'] = KTf;
  tab['v'] = KTv;
  tab['c'] = KTc;
  tab['/'] = KTslash;
  tab[','] = KTcomma;
  tab['.'] = KTperiod;
  tab['*'] = KTstar;
  tab['-'] = KTdash;
  tab['~'] = KTtilde;
  tab['`'] = KTbacktick;
  tab['\''] = KTtick;
  tab['Y'] = KTY;

  return OK;
}


int
init_hira_tab(tab)
KanaTab       tab;
{
  unsigned char kana_row = HIRA_ROW;
  unsigned char kana_col = HIRA_COL;
  unsigned char hi1 = kana_row;
  unsigned char lo1 = kana_col;
  unsigned char hi2 = 0x00;
  unsigned char lo2 = 0x00;

  if (!tab)
    return OOPS;


  /*
   * Fill in the single-letter entries.
   */
  hi1 = kana_row;
  lo1 = kana_col;
  tab[KTa][0][0][0][HI1] = hi1; tab[KTa][0][0][0][LO1] = lo1 + HL_A;
  tab[KTi][0][0][0][HI1] = hi1; tab[KTi][0][0][0][LO1] = lo1 + HL_I;
  tab[KTu][0][0][0][HI1] = hi1; tab[KTu][0][0][0][LO1] = lo1 + HL_U;
  tab[KTe][0][0][0][HI1] = hi1; tab[KTe][0][0][0][LO1] = lo1 + HL_E;
  tab[KTo][0][0][0][HI1] = hi1; tab[KTo][0][0][0][LO1] = lo1 + HL_O;


  tab[KT_][0][0][0][HI1] = hi1; tab[KT_][0][0][0][LO1] = lo1 + HL_tu;

  tab[KTN][0][0][0][HI1] = hi1; tab[KTN][0][0][0][LO1] = lo1 + HL_N;
  tab[KTn][KTspace][0][0][HI1] = hi1; 
  tab[KTn][KTspace][0][0][LO1] = lo1 + HL_N;

  tab[KTO][0][0][0][HI1] = hi1; tab[KTO][0][0][0][LO1] = lo1 + HL_O;
  tab[KTspace][KTo][KTspace][0][HI1] = hi1; 
  tab[KTspace][KTo][KTspace][0][LO1] = lo1 + HL_WO;

  /*
   * Some puctuation.
   */
  hi1 = PUNC_ROW;
  lo1 = PUNC_COL;

  tab[KTcomma   ][0][0][0][HI1] = hi1;
  tab[KTcomma   ][0][0][0][LO1] = lo1 + PL_comma;
  tab[KTperiod  ][0][0][0][HI1] = hi1;
  tab[KTperiod  ][0][0][0][LO1] = lo1 + PL_period;
  tab[KTstar    ][0][0][0][HI1] = hi1;
  tab[KTstar    ][0][0][0][LO1] = lo1 + PL_dot;
  tab[KTdash    ][0][0][0][HI1] = hi1;
  tab[KTdash    ][0][0][0][LO1] = lo1 + PL_dash;
  tab[KTtilde   ][0][0][0][HI1] = hi1;
  tab[KTtilde   ][0][0][0][LO1] = lo1 + PL_tilde;
  tab[KTbacktick][0][0][0][HI1] = hi1;
  tab[KTbacktick][0][0][0][LO1] = lo1 + PL_lquote;
  tab[KTtick    ][0][0][0][HI1] = hi1;
  tab[KTtick    ][0][0][0][LO1] = lo1 + PL_rquote;
  tab[KTY       ][0][0][0][HI1] = hi1;
  tab[KTY       ][0][0][0][LO1] = lo1 + PL_yen;
  tab[KTslash   ][KTslash][0][0][HI1] = hi1;
  tab[KTslash   ][KTslash][0][0][LO1] = lo1 + PL_slash;

  /*
   * Fill in the double-letter entries.
   */
  hi1 = kana_row;
  lo1 = kana_col;

  tab[KTy][KTa][0][0][HI1] = hi1; tab[KTy][KTa][0][0][LO1] = lo1 + HL_YA;
  tab[KTy][KTu][0][0][HI1] = hi1; tab[KTy][KTu][0][0][LO1] = lo1 + HL_YU;
  tab[KTy][KTo][0][0][HI1] = hi1; tab[KTy][KTo][0][0][LO1] = lo1 + HL_YO;

  tab[KTk][KTa][0][0][HI1] = hi1; tab[KTk][KTa][0][0][LO1] = lo1 + HL_KA;
  tab[KTk][KTi][0][0][HI1] = hi1; tab[KTk][KTi][0][0][LO1] = lo1 + HL_KI;
  tab[KTk][KTu][0][0][HI1] = hi1; tab[KTk][KTu][0][0][LO1] = lo1 + HL_KU;
  tab[KTk][KTe][0][0][HI1] = hi1; tab[KTk][KTe][0][0][LO1] = lo1 + HL_KE;
  tab[KTk][KTo][0][0][HI1] = hi1; tab[KTk][KTo][0][0][LO1] = lo1 + HL_KO;

  tab[KTg][KTa][0][0][HI1] = hi1; tab[KTg][KTa][0][0][LO1] = lo1 + HL_GA;
  tab[KTg][KTi][0][0][HI1] = hi1; tab[KTg][KTi][0][0][LO1] = lo1 + HL_GI;
  tab[KTg][KTu][0][0][HI1] = hi1; tab[KTg][KTu][0][0][LO1] = lo1 + HL_GU;
  tab[KTg][KTe][0][0][HI1] = hi1; tab[KTg][KTe][0][0][LO1] = lo1 + HL_GE;
  tab[KTg][KTo][0][0][HI1] = hi1; tab[KTg][KTo][0][0][LO1] = lo1 + HL_GO;

  tab[KTs][KTa][0][0][HI1] = hi1; tab[KTs][KTa][0][0][LO1] = lo1 + HL_SA;
  tab[KTs][KTi][0][0][HI1] = hi1; tab[KTs][KTi][0][0][LO1] = lo1 + HL_SI;
  tab[KTs][KTu][0][0][HI1] = hi1; tab[KTs][KTu][0][0][LO1] = lo1 + HL_SU;
  tab[KTs][KTe][0][0][HI1] = hi1; tab[KTs][KTe][0][0][LO1] = lo1 + HL_SE;
  tab[KTs][KTo][0][0][HI1] = hi1; tab[KTs][KTo][0][0][LO1] = lo1 + HL_SO;

  tab[KTz][KTa][0][0][HI1] = hi1; tab[KTz][KTa][0][0][LO1] = lo1 + HL_ZA;
  tab[KTz][KTi][0][0][HI1] = hi1; tab[KTz][KTi][0][0][LO1] = lo1 + HL_ZI;
  tab[KTz][KTu][0][0][HI1] = hi1; tab[KTz][KTu][0][0][LO1] = lo1 + HL_ZU;
  tab[KTz][KTe][0][0][HI1] = hi1; tab[KTz][KTe][0][0][LO1] = lo1 + HL_ZE;
  tab[KTz][KTo][0][0][HI1] = hi1; tab[KTz][KTo][0][0][LO1] = lo1 + HL_ZO;
  
  /*
   * Add ji ->zi:
   */
  tab[KTj][KTi][0][0][HI1] = hi1; tab[KTj][KTi][0][0][LO1] = lo1 + HL_ZI;


  tab[KTt][KTa][0][0][HI1] = hi1; tab[KTt][KTa][0][0][LO1] = lo1 + HL_TA;
  tab[KTt][KTi][0][0][HI1] = hi1; tab[KTt][KTi][0][0][LO1] = lo1 + HL_TI;
  tab[KTt][KTu][0][0][HI1] = hi1; tab[KTt][KTu][0][0][LO1] = lo1 + HL_TU;
  tab[KTt][KTe][0][0][HI1] = hi1; tab[KTt][KTe][0][0][LO1] = lo1 + HL_TE;
  tab[KTt][KTo][0][0][HI1] = hi1; tab[KTt][KTo][0][0][LO1] = lo1 + HL_TO;

  tab[KTt][KTs][KTu][0][HI1] = hi1; 
  tab[KTt][KTs][KTu][0][LO1] = lo1 + HL_TU;
  tab[KTc][KTh][KTi][0][HI1] = hi1; 
  tab[KTc][KTh][KTi][0][LO1] = lo1 + HL_TI;

  tab[KTd][KTa][0][0][HI1] = hi1; tab[KTd][KTa][0][0][LO1] = lo1 + HL_DA;
  tab[KTd][KTi][0][0][HI1] = hi1; tab[KTd][KTi][0][0][LO1] = lo1 + HL_DI;
  tab[KTd][KTu][0][0][HI1] = hi1; tab[KTd][KTu][0][0][LO1] = lo1 + HL_DU;
  tab[KTd][KTe][0][0][HI1] = hi1; tab[KTd][KTe][0][0][LO1] = lo1 + HL_DE;
  tab[KTd][KTo][0][0][HI1] = hi1; tab[KTd][KTo][0][0][LO1] = lo1 + HL_DO;

  tab[KTn][KTa][0][0][HI1] = hi1; tab[KTn][KTa][0][0][LO1] = lo1 + HL_NA;
  tab[KTn][KTi][0][0][HI1] = hi1; tab[KTn][KTi][0][0][LO1] = lo1 + HL_NI;
  tab[KTn][KTu][0][0][HI1] = hi1; tab[KTn][KTu][0][0][LO1] = lo1 + HL_NU;
  tab[KTn][KTe][0][0][HI1] = hi1; tab[KTn][KTe][0][0][LO1] = lo1 + HL_NE;
  tab[KTn][KTo][0][0][HI1] = hi1; tab[KTn][KTo][0][0][LO1] = lo1 + HL_NO;

  tab[KTh][KTa][0][0][HI1] = hi1; tab[KTh][KTa][0][0][LO1] = lo1 + HL_HA;
  tab[KTh][KTi][0][0][HI1] = hi1; tab[KTh][KTi][0][0][LO1] = lo1 + HL_HI;
  tab[KTh][KTu][0][0][HI1] = hi1; tab[KTh][KTu][0][0][LO1] = lo1 + HL_HU;
  tab[KTh][KTe][0][0][HI1] = hi1; tab[KTh][KTe][0][0][LO1] = lo1 + HL_HE;
  tab[KTh][KTo][0][0][HI1] = hi1; tab[KTh][KTo][0][0][LO1] = lo1 + HL_HO;


  tab[KTspace][KTw][KTa][KTspace][HI1] = hi1; 
  tab[KTspace][KTw][KTa][KTspace][LO1] = lo1 + HL_HA;

  tab[KTf][KTu][0][0][HI1] = hi1; tab[KTf][KTu][0][0][LO1] = lo1 + HL_HU;

  tab[KTE][0][0][0][HI1] = hi1; tab[KTE][0][0][0][LO1] = lo1 + HL_E;
  tab[KTspace][KTe][KTspace][0][HI1] = hi1; 
  tab[KTspace][KTe][KTspace][0][LO1] = lo1 + HL_HE;


  tab[KTb][KTa][0][0][HI1] = hi1; tab[KTb][KTa][0][0][LO1] = lo1 + HL_BA;
  tab[KTb][KTi][0][0][HI1] = hi1; tab[KTb][KTi][0][0][LO1] = lo1 + HL_BI;
  tab[KTb][KTu][0][0][HI1] = hi1; tab[KTb][KTu][0][0][LO1] = lo1 + HL_BU;
  tab[KTb][KTe][0][0][HI1] = hi1; tab[KTb][KTe][0][0][LO1] = lo1 + HL_BE;
  tab[KTb][KTo][0][0][HI1] = hi1; tab[KTb][KTo][0][0][LO1] = lo1 + HL_BO;

  tab[KTp][KTa][0][0][HI1] = hi1; tab[KTp][KTa][0][0][LO1] = lo1 + HL_PA;
  tab[KTp][KTi][0][0][HI1] = hi1; tab[KTp][KTi][0][0][LO1] = lo1 + HL_PI;
  tab[KTp][KTu][0][0][HI1] = hi1; tab[KTp][KTu][0][0][LO1] = lo1 + HL_PU;
  tab[KTp][KTe][0][0][HI1] = hi1; tab[KTp][KTe][0][0][LO1] = lo1 + HL_PE;
  tab[KTp][KTo][0][0][HI1] = hi1; tab[KTp][KTo][0][0][LO1] = lo1 + HL_PO;

  tab[KTm][KTa][0][0][HI1] = hi1; tab[KTm][KTa][0][0][LO1] = lo1 + HL_MA;
  tab[KTm][KTi][0][0][HI1] = hi1; tab[KTm][KTi][0][0][LO1] = lo1 + HL_MI;
  tab[KTm][KTu][0][0][HI1] = hi1; tab[KTm][KTu][0][0][LO1] = lo1 + HL_MU;
  tab[KTm][KTe][0][0][HI1] = hi1; tab[KTm][KTe][0][0][LO1] = lo1 + HL_ME;
  tab[KTm][KTo][0][0][HI1] = hi1; tab[KTm][KTo][0][0][LO1] = lo1 + HL_MO;

  tab[KTr][KTa][0][0][HI1] = hi1; tab[KTr][KTa][0][0][LO1] = lo1 + HL_RA;
  tab[KTr][KTi][0][0][HI1] = hi1; tab[KTr][KTi][0][0][LO1] = lo1 + HL_RI;
  tab[KTr][KTu][0][0][HI1] = hi1; tab[KTr][KTu][0][0][LO1] = lo1 + HL_RU;
  tab[KTr][KTe][0][0][HI1] = hi1; tab[KTr][KTe][0][0][LO1] = lo1 + HL_RE;
  tab[KTr][KTo][0][0][HI1] = hi1; tab[KTr][KTo][0][0][LO1] = lo1 + HL_RO;

  tab[KTw][KTa][0][0][HI1] = hi1; tab[KTw][KTa][0][0][LO1] = lo1 + HL_WA;
  tab[KTW][KTA][0][0][HI1] = hi1; tab[KTW][KTA][0][0][LO1] = lo1 + HL_WA;

  tab[KTw][KTi][0][0][HI1] = hi1; tab[KTw][KTi][0][0][LO1] = lo1 + HL_WI;
  tab[KTw][KTe][0][0][HI1] = hi1; tab[KTw][KTe][0][0][LO1] = lo1 + HL_WE;
  tab[KTw][KTo][0][0][HI1] = hi1; tab[KTw][KTo][0][0][LO1] = lo1 + HL_WO;

  /*
   * Fill in the triple-letter entries.
   */
  hi1 = kana_row;
  lo1 = kana_col;
  hi2 = kana_row;
  lo2 = kana_col;

  tab[KTk][KTy][KTa][0][HI1] = hi1; tab[KTk][KTy][KTa][0][LO1] = lo1 + HL_KI;
  tab[KTk][KTy][KTu][0][HI1] = hi1; tab[KTk][KTy][KTu][0][LO1] = lo1 + HL_KI;
  tab[KTk][KTy][KTo][0][HI1] = hi1; tab[KTk][KTy][KTo][0][LO1] = lo1 + HL_KI;

  tab[KTk][KTy][KTa][0][HI2] = hi2; tab[KTk][KTy][KTa][0][LO2] = lo2 + HL_ya;
  tab[KTk][KTy][KTu][0][HI2] = hi2; tab[KTk][KTy][KTu][0][LO2] = lo2 + HL_yu;
  tab[KTk][KTy][KTo][0][HI2] = hi2; tab[KTk][KTy][KTo][0][LO2] = lo2 + HL_yo;

  tab[KTg][KTy][KTa][0][HI1] = hi1; tab[KTg][KTy][KTa][0][LO1] = lo1 + HL_GI;
  tab[KTg][KTy][KTu][0][HI1] = hi1; tab[KTg][KTy][KTu][0][LO1] = lo1 + HL_GI;
  tab[KTg][KTy][KTo][0][HI1] = hi1; tab[KTg][KTy][KTo][0][LO1] = lo1 + HL_GI;

  tab[KTg][KTy][KTa][0][HI2] = hi2; tab[KTg][KTy][KTa][0][LO2] = lo2 + HL_ya;
  tab[KTg][KTy][KTu][0][HI2] = hi2; tab[KTg][KTy][KTu][0][LO2] = lo2 + HL_yu;
  tab[KTg][KTy][KTo][0][HI2] = hi2; tab[KTg][KTy][KTo][0][LO2] = lo2 + HL_yo;

  tab[KTs][KTy][KTa][0][HI1] = hi1; tab[KTs][KTy][KTa][0][LO1] = lo1 + HL_SI;
  tab[KTs][KTy][KTu][0][HI1] = hi1; tab[KTs][KTy][KTu][0][LO1] = lo1 + HL_SI;
  tab[KTs][KTy][KTo][0][HI1] = hi1; tab[KTs][KTy][KTo][0][LO1] = lo1 + HL_SI;

  tab[KTs][KTy][KTa][0][HI2] = hi2; tab[KTs][KTy][KTa][0][LO2] = lo2 + HL_ya;
  tab[KTs][KTy][KTu][0][HI2] = hi2; tab[KTs][KTy][KTu][0][LO2] = lo2 + HL_yu;
  tab[KTs][KTy][KTo][0][HI2] = hi2; tab[KTs][KTy][KTo][0][LO2] = lo2 + HL_yo;

  tab[KTz][KTy][KTa][0][HI1] = hi1; tab[KTz][KTy][KTa][0][LO1] = lo1 + HL_ZI;
  tab[KTz][KTy][KTu][0][HI1] = hi1; tab[KTz][KTy][KTu][0][LO1] = lo1 + HL_ZI;
  tab[KTz][KTy][KTo][0][HI1] = hi1; tab[KTz][KTy][KTo][0][LO1] = lo1 + HL_ZI;

  tab[KTz][KTy][KTa][0][HI2] = hi2; tab[KTz][KTy][KTa][0][LO2] = lo2 + HL_ya;
  tab[KTz][KTy][KTu][0][HI2] = hi2; tab[KTz][KTy][KTu][0][LO2] = lo2 + HL_yu;
  tab[KTz][KTy][KTo][0][HI2] = hi2; tab[KTz][KTy][KTo][0][LO2] = lo2 + HL_yo;

  /*
   * Add ja, ju, jo -> zya, zyu, zyo:
   */

  tab[KTj][KTa][0][0][HI1] = hi1; tab[KTj][KTa][0][0][LO1] = lo1 + HL_ZI;
  tab[KTj][KTu][0][0][HI1] = hi1; tab[KTj][KTu][0][0][LO1] = lo1 + HL_ZI;
  tab[KTj][KTo][0][0][HI1] = hi1; tab[KTj][KTo][0][0][LO1] = lo1 + HL_ZI;

  tab[KTj][KTa][0][0][HI2] = hi2; tab[KTj][KTa][0][0][LO2] = lo2 + HL_ya;
  tab[KTj][KTu][0][0][HI2] = hi2; tab[KTj][KTu][0][0][LO2] = lo2 + HL_yu;
  tab[KTj][KTo][0][0][HI2] = hi2; tab[KTj][KTo][0][0][LO2] = lo2 + HL_yo;


  tab[KTt][KTy][KTa][0][HI1] = hi1; tab[KTt][KTy][KTa][0][LO1] = lo1 + HL_TI;
  tab[KTt][KTy][KTu][0][HI1] = hi1; tab[KTt][KTy][KTu][0][LO1] = lo1 + HL_TI;
  tab[KTt][KTy][KTo][0][HI1] = hi1; tab[KTt][KTy][KTo][0][LO1] = lo1 + HL_TI;

  tab[KTt][KTy][KTa][0][HI2] = hi2; tab[KTt][KTy][KTa][0][LO2] = lo2 + HL_ya;
  tab[KTt][KTy][KTu][0][HI2] = hi2; tab[KTt][KTy][KTu][0][LO2] = lo2 + HL_yu;
  tab[KTt][KTy][KTo][0][HI2] = hi2; tab[KTt][KTy][KTo][0][LO2] = lo2 + HL_yo;


  /*
   * Add cha -> tya, chu -> tyu, cho -> tyo:
   */
  tab[KTc][KTh][KTa][0][HI1] = hi1; tab[KTc][KTh][KTa][0][LO1] = lo1 + HL_TI;
  tab[KTc][KTh][KTu][0][HI1] = hi1; tab[KTc][KTh][KTu][0][LO1] = lo1 + HL_TI;
  tab[KTc][KTh][KTo][0][HI1] = hi1; tab[KTc][KTh][KTo][0][LO1] = lo1 + HL_TI;

  tab[KTc][KTh][KTa][0][HI2] = hi2; tab[KTc][KTh][KTa][0][LO2] = lo2 + HL_ya;
  tab[KTc][KTh][KTu][0][HI2] = hi2; tab[KTc][KTh][KTu][0][LO2] = lo2 + HL_yu;
  tab[KTc][KTh][KTo][0][HI2] = hi2; tab[KTc][KTh][KTo][0][LO2] = lo2 + HL_yo;


  tab[KTn][KTy][KTa][0][HI1] = hi1; tab[KTn][KTy][KTa][0][LO1] = lo1 + HL_NI;
  tab[KTn][KTy][KTu][0][HI1] = hi1; tab[KTn][KTy][KTu][0][LO1] = lo1 + HL_NI;
  tab[KTn][KTy][KTo][0][HI1] = hi1; tab[KTn][KTy][KTo][0][LO1] = lo1 + HL_NI;

  tab[KTn][KTy][KTa][0][HI2] = hi2; tab[KTn][KTy][KTa][0][LO2] = lo2 + HL_ya;
  tab[KTn][KTy][KTu][0][HI2] = hi2; tab[KTn][KTy][KTu][0][LO2] = lo2 + HL_yu;
  tab[KTn][KTy][KTo][0][HI2] = hi2; tab[KTn][KTy][KTo][0][LO2] = lo2 + HL_yo;

  tab[KTh][KTy][KTa][0][HI1] = hi1; tab[KTh][KTy][KTa][0][LO1] = lo1 + HL_HI;
  tab[KTh][KTy][KTu][0][HI1] = hi1; tab[KTh][KTy][KTu][0][LO1] = lo1 + HL_HI;
  tab[KTh][KTy][KTo][0][HI1] = hi1; tab[KTh][KTy][KTo][0][LO1] = lo1 + HL_HI;

  tab[KTh][KTy][KTa][0][HI2] = hi2; tab[KTh][KTy][KTa][0][LO2] = lo2 + HL_ya;
  tab[KTh][KTy][KTu][0][HI2] = hi2; tab[KTh][KTy][KTu][0][LO2] = lo2 + HL_yu;
  tab[KTh][KTy][KTo][0][HI2] = hi2; tab[KTh][KTy][KTo][0][LO2] = lo2 + HL_yo;

  tab[KTb][KTy][KTa][0][HI1] = hi1; tab[KTb][KTy][KTa][0][LO1] = lo1 + HL_BI;
  tab[KTb][KTy][KTu][0][HI1] = hi1; tab[KTb][KTy][KTu][0][LO1] = lo1 + HL_BI;
  tab[KTb][KTy][KTo][0][HI1] = hi1; tab[KTb][KTy][KTo][0][LO1] = lo1 + HL_BI;

  tab[KTb][KTy][KTa][0][HI2] = hi2; tab[KTb][KTy][KTa][0][LO2] = lo2 + HL_ya;
  tab[KTb][KTy][KTu][0][HI2] = hi2; tab[KTb][KTy][KTu][0][LO2] = lo2 + HL_yu;
  tab[KTb][KTy][KTo][0][HI2] = hi2; tab[KTb][KTy][KTo][0][LO2] = lo2 + HL_yo;

  tab[KTp][KTy][KTa][0][HI1] = hi1; tab[KTp][KTy][KTa][0][LO1] = lo1 + HL_PI;
  tab[KTp][KTy][KTu][0][HI1] = hi1; tab[KTp][KTy][KTu][0][LO1] = lo1 + HL_PI;
  tab[KTp][KTy][KTo][0][HI1] = hi1; tab[KTp][KTy][KTo][0][LO1] = lo1 + HL_PI;

  tab[KTp][KTy][KTa][0][HI2] = hi2; tab[KTp][KTy][KTa][0][LO2] = lo2 + HL_ya;
  tab[KTp][KTy][KTu][0][HI2] = hi2; tab[KTp][KTy][KTu][0][LO2] = lo2 + HL_yu;
  tab[KTp][KTy][KTo][0][HI2] = hi2; tab[KTp][KTy][KTo][0][LO2] = lo2 + HL_yo;

  tab[KTm][KTy][KTa][0][HI1] = hi1; tab[KTm][KTy][KTa][0][LO1] = lo1 + HL_MI;
  tab[KTm][KTy][KTu][0][HI1] = hi1; tab[KTm][KTy][KTu][0][LO1] = lo1 + HL_MI;
  tab[KTm][KTy][KTo][0][HI1] = hi1; tab[KTm][KTy][KTo][0][LO1] = lo1 + HL_MI;

  tab[KTm][KTy][KTa][0][HI2] = hi2; tab[KTm][KTy][KTa][0][LO2] = lo2 + HL_ya;
  tab[KTm][KTy][KTu][0][HI2] = hi2; tab[KTm][KTy][KTu][0][LO2] = lo2 + HL_yu;
  tab[KTm][KTy][KTo][0][HI2] = hi2; tab[KTm][KTy][KTo][0][LO2] = lo2 + HL_yo;

  tab[KTr][KTy][KTa][0][HI1] = hi1; tab[KTr][KTy][KTa][0][LO1] = lo1 + HL_RI;
  tab[KTr][KTy][KTu][0][HI1] = hi1; tab[KTr][KTy][KTu][0][LO1] = lo1 + HL_RI;
  tab[KTr][KTy][KTo][0][HI1] = hi1; tab[KTr][KTy][KTo][0][LO1] = lo1 + HL_RI;

  tab[KTr][KTy][KTa][0][HI2] = hi2; tab[KTr][KTy][KTa][0][LO2] = lo2 + HL_ya;
  tab[KTr][KTy][KTu][0][HI2] = hi2; tab[KTr][KTy][KTu][0][LO2] = lo2 + HL_yu;
  tab[KTr][KTy][KTo][0][HI2] = hi2; tab[KTr][KTy][KTo][0][LO2] = lo2 + HL_yo;


  /*
   * Lower-case equivalents:
   */
  tab[KTslash][KTa][0][0][HI1] = hi1; 
  tab[KTslash][KTa][0][0][LO1] = lo1 + HL_a;
  tab[KTslash][KTi][0][0][HI1] = hi1; 
  tab[KTslash][KTi][0][0][LO1] = lo1 + HL_i;
  tab[KTslash][KTu][0][0][HI1] = hi1; 
  tab[KTslash][KTu][0][0][LO1] = lo1 + HL_u;
  tab[KTslash][KTe][0][0][HI1] = hi1; 
  tab[KTslash][KTe][0][0][LO1] = lo1 + HL_e;
  tab[KTslash][KTo][0][0][HI1] = hi1; 
  tab[KTslash][KTo][0][0][LO1] = lo1 + HL_o;

  tab[KTslash][KTt][KTu][0][HI1] = hi1; 
  tab[KTslash][KTt][KTu][0][LO1] = lo1 + HL_tu;

  tab[KTslash][KTw][KTa][0][HI1] = hi1; 
  tab[KTslash][KTw][KTa][0][LO1] = lo1 + HL_wa;

  tab[KTslash][KTy][KTa][0][HI1] = hi1; 
  tab[KTslash][KTy][KTa][0][LO1] = lo1 + HL_ya;
  tab[KTslash][KTy][KTu][0][HI1] = hi1; 
  tab[KTslash][KTy][KTu][0][LO1] = lo1 + HL_yu;
  tab[KTslash][KTy][KTo][0][HI1] = hi1; 
  tab[KTslash][KTy][KTo][0][LO1] = lo1 + HL_yo;

  return OK;
}


int
init_kata_tab(tab)
KanaTab       tab;
{
  unsigned char kana_row = KATA_ROW;
  unsigned char kana_col = KATA_COL;
  unsigned char hi1 = kana_row;
  unsigned char lo1 = kana_col;
  unsigned char hi2 = 0x00;
  unsigned char lo2 = 0x00;

  if (!tab)
    return OOPS;

  /*
   * Fill in the single-letter entries.
   */
  hi1 = kana_row;
  lo1 = kana_col;
  tab[KTa][0][0][0][HI1] = hi1; tab[KTa][0][0][0][LO1] = lo1 + KL_A;
  tab[KTi][0][0][0][HI1] = hi1; tab[KTi][0][0][0][LO1] = lo1 + KL_I;
  tab[KTu][0][0][0][HI1] = hi1; tab[KTu][0][0][0][LO1] = lo1 + KL_U;
  tab[KTe][0][0][0][HI1] = hi1; tab[KTe][0][0][0][LO1] = lo1 + KL_E;
  tab[KTo][0][0][0][HI1] = hi1; tab[KTo][0][0][0][LO1] = lo1 + KL_O;


  tab[KT_][0][0][0][HI1] = hi1; tab[KT_][0][0][0][LO1] = lo1 + KL_tu;

  tab[KTN][0][0][0][HI1] = hi1; tab[KTN][0][0][0][LO1] = lo1 + KL_N;
  tab[KTn][KTspace][0][0][HI1] = hi1; 
  tab[KTn][KTspace][0][0][LO1] = lo1 + KL_N;

  tab[KTO][0][0][0][HI1] = hi1; tab[KTO][0][0][0][LO1] = lo1 + KL_O;
  tab[KTspace][KTo][KTspace][0][HI1] = hi1; 
  tab[KTspace][KTo][KTspace][0][LO1] = lo1 + KL_WO;

  /*
   * Some puctuation.
   */
  hi1 = PUNC_ROW;
  lo1 = PUNC_COL;

  tab[KTcomma   ][0][0][0][HI1] = hi1;
  tab[KTcomma   ][0][0][0][LO1] = lo1 + PL_comma;
  tab[KTperiod  ][0][0][0][HI1] = hi1;
  tab[KTperiod  ][0][0][0][LO1] = lo1 + PL_period;
  tab[KTstar    ][0][0][0][HI1] = hi1;
  tab[KTstar    ][0][0][0][LO1] = lo1 + PL_dot;
  tab[KTdash    ][0][0][0][HI1] = hi1;
  tab[KTdash    ][0][0][0][LO1] = lo1 + PL_dash;
  tab[KTtilde   ][0][0][0][HI1] = hi1;
  tab[KTtilde   ][0][0][0][LO1] = lo1 + PL_tilde;
  tab[KTbacktick][0][0][0][HI1] = hi1;
  tab[KTbacktick][0][0][0][LO1] = lo1 + PL_lquote;
  tab[KTtick    ][0][0][0][HI1] = hi1;
  tab[KTtick    ][0][0][0][LO1] = lo1 + PL_rquote;
  tab[KTY       ][0][0][0][HI1] = hi1;
  tab[KTY       ][0][0][0][LO1] = lo1 + PL_yen;
  tab[KTslash   ][KTslash][0][0][HI1] = hi1;
  tab[KTslash   ][KTslash][0][0][LO1] = lo1 + PL_slash;

  /*
   * Fill in the double-letter entries.
   */
  hi1 = kana_row;
  lo1 = kana_col;

  tab[KTy][KTa][0][0][HI1] = hi1; tab[KTy][KTa][0][0][LO1] = lo1 + KL_YA;
  tab[KTy][KTu][0][0][HI1] = hi1; tab[KTy][KTu][0][0][LO1] = lo1 + KL_YU;
  tab[KTy][KTo][0][0][HI1] = hi1; tab[KTy][KTo][0][0][LO1] = lo1 + KL_YO;

  tab[KTk][KTa][0][0][HI1] = hi1; tab[KTk][KTa][0][0][LO1] = lo1 + KL_KA;
  tab[KTk][KTi][0][0][HI1] = hi1; tab[KTk][KTi][0][0][LO1] = lo1 + KL_KI;
  tab[KTk][KTu][0][0][HI1] = hi1; tab[KTk][KTu][0][0][LO1] = lo1 + KL_KU;
  tab[KTk][KTe][0][0][HI1] = hi1; tab[KTk][KTe][0][0][LO1] = lo1 + KL_KE;
  tab[KTk][KTo][0][0][HI1] = hi1; tab[KTk][KTo][0][0][LO1] = lo1 + KL_KO;

  tab[KTg][KTa][0][0][HI1] = hi1; tab[KTg][KTa][0][0][LO1] = lo1 + KL_GA;
  tab[KTg][KTi][0][0][HI1] = hi1; tab[KTg][KTi][0][0][LO1] = lo1 + KL_GI;
  tab[KTg][KTu][0][0][HI1] = hi1; tab[KTg][KTu][0][0][LO1] = lo1 + KL_GU;
  tab[KTg][KTe][0][0][HI1] = hi1; tab[KTg][KTe][0][0][LO1] = lo1 + KL_GE;
  tab[KTg][KTo][0][0][HI1] = hi1; tab[KTg][KTo][0][0][LO1] = lo1 + KL_GO;

  tab[KTs][KTa][0][0][HI1] = hi1; tab[KTs][KTa][0][0][LO1] = lo1 + KL_SA;
  tab[KTs][KTi][0][0][HI1] = hi1; tab[KTs][KTi][0][0][LO1] = lo1 + KL_SI;
  tab[KTs][KTu][0][0][HI1] = hi1; tab[KTs][KTu][0][0][LO1] = lo1 + KL_SU;
  tab[KTs][KTe][0][0][HI1] = hi1; tab[KTs][KTe][0][0][LO1] = lo1 + KL_SE;
  tab[KTs][KTo][0][0][HI1] = hi1; tab[KTs][KTo][0][0][LO1] = lo1 + KL_SO;

  tab[KTz][KTa][0][0][HI1] = hi1; tab[KTz][KTa][0][0][LO1] = lo1 + KL_ZA;
  tab[KTz][KTi][0][0][HI1] = hi1; tab[KTz][KTi][0][0][LO1] = lo1 + KL_ZI;
  tab[KTz][KTu][0][0][HI1] = hi1; tab[KTz][KTu][0][0][LO1] = lo1 + KL_ZU;
  tab[KTz][KTe][0][0][HI1] = hi1; tab[KTz][KTe][0][0][LO1] = lo1 + KL_ZE;
  tab[KTz][KTo][0][0][HI1] = hi1; tab[KTz][KTo][0][0][LO1] = lo1 + KL_ZO;

  /*
   * Add ji ->zi:
   */
  tab[KTj][KTi][0][0][HI1] = hi1; tab[KTj][KTi][0][0][LO1] = lo1 + HL_ZI;


  tab[KTt][KTa][0][0][HI1] = hi1; tab[KTt][KTa][0][0][LO1] = lo1 + KL_TA;
  tab[KTt][KTi][0][0][HI1] = hi1; tab[KTt][KTi][0][0][LO1] = lo1 + KL_TI;
  tab[KTt][KTu][0][0][HI1] = hi1; tab[KTt][KTu][0][0][LO1] = lo1 + KL_TU;
  tab[KTt][KTe][0][0][HI1] = hi1; tab[KTt][KTe][0][0][LO1] = lo1 + KL_TE;
  tab[KTt][KTo][0][0][HI1] = hi1; tab[KTt][KTo][0][0][LO1] = lo1 + KL_TO;

  tab[KTt][KTs][KTu][0][HI1] = hi1; 
  tab[KTt][KTs][KTu][0][LO1] = lo1 + KL_TU;
  tab[KTc][KTh][KTi][0][HI1] = hi1; 
  tab[KTc][KTh][KTi][0][LO1] = lo1 + KL_TI;

  tab[KTd][KTa][0][0][HI1] = hi1; tab[KTd][KTa][0][0][LO1] = lo1 + KL_DA;
  tab[KTd][KTi][0][0][HI1] = hi1; tab[KTd][KTi][0][0][LO1] = lo1 + KL_DI;
  tab[KTd][KTu][0][0][HI1] = hi1; tab[KTd][KTu][0][0][LO1] = lo1 + KL_DU;
  tab[KTd][KTe][0][0][HI1] = hi1; tab[KTd][KTe][0][0][LO1] = lo1 + KL_DE;
  tab[KTd][KTo][0][0][HI1] = hi1; tab[KTd][KTo][0][0][LO1] = lo1 + KL_DO;

  tab[KTn][KTa][0][0][HI1] = hi1; tab[KTn][KTa][0][0][LO1] = lo1 + KL_NA;
  tab[KTn][KTi][0][0][HI1] = hi1; tab[KTn][KTi][0][0][LO1] = lo1 + KL_NI;
  tab[KTn][KTu][0][0][HI1] = hi1; tab[KTn][KTu][0][0][LO1] = lo1 + KL_NU;
  tab[KTn][KTe][0][0][HI1] = hi1; tab[KTn][KTe][0][0][LO1] = lo1 + KL_NE;
  tab[KTn][KTo][0][0][HI1] = hi1; tab[KTn][KTo][0][0][LO1] = lo1 + KL_NO;

  tab[KTh][KTa][0][0][HI1] = hi1; tab[KTh][KTa][0][0][LO1] = lo1 + KL_HA;
  tab[KTh][KTi][0][0][HI1] = hi1; tab[KTh][KTi][0][0][LO1] = lo1 + KL_HI;
  tab[KTh][KTu][0][0][HI1] = hi1; tab[KTh][KTu][0][0][LO1] = lo1 + KL_HU;
  tab[KTh][KTe][0][0][HI1] = hi1; tab[KTh][KTe][0][0][LO1] = lo1 + KL_HE;
  tab[KTh][KTo][0][0][HI1] = hi1; tab[KTh][KTo][0][0][LO1] = lo1 + KL_HO;


  tab[KTspace][KTw][KTa][KTspace][HI1] = hi1; 
  tab[KTspace][KTw][KTa][KTspace][LO1] = lo1 + KL_HA;

  tab[KTf][KTu][0][0][HI1] = hi1; tab[KTf][KTu][0][0][LO1] = lo1 + KL_HU;

  tab[KTE][0][0][0][HI1] = hi1; tab[KTE][0][0][0][LO1] = lo1 + KL_E;
  tab[KTspace][KTe][KTspace][0][HI1] = hi1; 
  tab[KTspace][KTe][KTspace][0][LO1] = lo1 + KL_HE;


  tab[KTb][KTa][0][0][HI1] = hi1; tab[KTb][KTa][0][0][LO1] = lo1 + KL_BA;
  tab[KTb][KTi][0][0][HI1] = hi1; tab[KTb][KTi][0][0][LO1] = lo1 + KL_BI;
  tab[KTb][KTu][0][0][HI1] = hi1; tab[KTb][KTu][0][0][LO1] = lo1 + KL_BU;
  tab[KTb][KTe][0][0][HI1] = hi1; tab[KTb][KTe][0][0][LO1] = lo1 + KL_BE;
  tab[KTb][KTo][0][0][HI1] = hi1; tab[KTb][KTo][0][0][LO1] = lo1 + KL_BO;

  tab[KTp][KTa][0][0][HI1] = hi1; tab[KTp][KTa][0][0][LO1] = lo1 + KL_PA;
  tab[KTp][KTi][0][0][HI1] = hi1; tab[KTp][KTi][0][0][LO1] = lo1 + KL_PI;
  tab[KTp][KTu][0][0][HI1] = hi1; tab[KTp][KTu][0][0][LO1] = lo1 + KL_PU;
  tab[KTp][KTe][0][0][HI1] = hi1; tab[KTp][KTe][0][0][LO1] = lo1 + KL_PE;
  tab[KTp][KTo][0][0][HI1] = hi1; tab[KTp][KTo][0][0][LO1] = lo1 + KL_PO;

  tab[KTm][KTa][0][0][HI1] = hi1; tab[KTm][KTa][0][0][LO1] = lo1 + KL_MA;
  tab[KTm][KTi][0][0][HI1] = hi1; tab[KTm][KTi][0][0][LO1] = lo1 + KL_MI;
  tab[KTm][KTu][0][0][HI1] = hi1; tab[KTm][KTu][0][0][LO1] = lo1 + KL_MU;
  tab[KTm][KTe][0][0][HI1] = hi1; tab[KTm][KTe][0][0][LO1] = lo1 + KL_ME;
  tab[KTm][KTo][0][0][HI1] = hi1; tab[KTm][KTo][0][0][LO1] = lo1 + KL_MO;

  tab[KTr][KTa][0][0][HI1] = hi1; tab[KTr][KTa][0][0][LO1] = lo1 + KL_RA;
  tab[KTr][KTi][0][0][HI1] = hi1; tab[KTr][KTi][0][0][LO1] = lo1 + KL_RI;
  tab[KTr][KTu][0][0][HI1] = hi1; tab[KTr][KTu][0][0][LO1] = lo1 + KL_RU;
  tab[KTr][KTe][0][0][HI1] = hi1; tab[KTr][KTe][0][0][LO1] = lo1 + KL_RE;
  tab[KTr][KTo][0][0][HI1] = hi1; tab[KTr][KTo][0][0][LO1] = lo1 + KL_RO;

  tab[KTw][KTa][0][0][HI1] = hi1; tab[KTw][KTa][0][0][LO1] = lo1 + KL_WA;
  tab[KTW][KTA][0][0][HI1] = hi1; tab[KTW][KTA][0][0][LO1] = lo1 + KL_WA;

  tab[KTw][KTi][0][0][HI1] = hi1; tab[KTw][KTi][0][0][LO1] = lo1 + KL_WI;
  tab[KTw][KTe][0][0][HI1] = hi1; tab[KTw][KTe][0][0][LO1] = lo1 + KL_WE;
  tab[KTw][KTo][0][0][HI1] = hi1; tab[KTw][KTo][0][0][LO1] = lo1 + KL_WO;

  /*
   * Lower-case equivalents:
   */
  tab[KTslash][KTa][0][0][HI1] = hi1; 
  tab[KTslash][KTa][0][0][LO1] = lo1 + KL_a;
  tab[KTslash][KTi][0][0][HI1] = hi1; 
  tab[KTslash][KTi][0][0][LO1] = lo1 + KL_i;
  tab[KTslash][KTu][0][0][HI1] = hi1; 
  tab[KTslash][KTu][0][0][LO1] = lo1 + KL_u;
  tab[KTslash][KTe][0][0][HI1] = hi1; 
  tab[KTslash][KTe][0][0][LO1] = lo1 + KL_e;
  tab[KTslash][KTo][0][0][HI1] = hi1; 
  tab[KTslash][KTo][0][0][LO1] = lo1 + KL_o;

  tab[KTslash][KTt][KTu][0][HI1] = hi1; 
  tab[KTslash][KTt][KTu][0][LO1] = lo1 + KL_tu;

  tab[KTslash][KTw][KTa][0][HI1] = hi1; 
  tab[KTslash][KTw][KTa][0][LO1] = lo1 + KL_wa;

  tab[KTslash][KTy][KTa][0][HI1] = hi1; 
  tab[KTslash][KTy][KTa][0][LO1] = lo1 + KL_ya;
  tab[KTslash][KTy][KTu][0][HI1] = hi1; 
  tab[KTslash][KTy][KTu][0][LO1] = lo1 + KL_yu;
  tab[KTslash][KTy][KTo][0][HI1] = hi1; 
  tab[KTslash][KTy][KTo][0][LO1] = lo1 + KL_yo;

  tab[KTslash][KTk][KTa][0][HI1] = hi1; 
  tab[KTslash][KTk][KTa][0][LO1] = lo1 + KL_ka;
  tab[KTslash][KTk][KTe][0][HI1] = hi1; 
  tab[KTslash][KTk][KTe][0][LO1] = lo1 + KL_ke;

  /*
   * Fill in the triple-letter entries.
   */
  hi1 = kana_row;
  lo1 = kana_col;
  hi2 = kana_row;
  lo2 = kana_col;

  tab[KTk][KTy][KTa][0][HI1] = hi1; tab[KTk][KTy][KTa][0][LO1] = lo1 + KL_KI;
  tab[KTk][KTy][KTu][0][HI1] = hi1; tab[KTk][KTy][KTu][0][LO1] = lo1 + KL_KI;
  tab[KTk][KTy][KTo][0][HI1] = hi1; tab[KTk][KTy][KTo][0][LO1] = lo1 + KL_KI;

  tab[KTk][KTy][KTa][0][HI2] = hi2; tab[KTk][KTy][KTa][0][LO2] = lo2 + KL_ya;
  tab[KTk][KTy][KTu][0][HI2] = hi2; tab[KTk][KTy][KTu][0][LO2] = lo2 + KL_yu;
  tab[KTk][KTy][KTo][0][HI2] = hi2; tab[KTk][KTy][KTo][0][LO2] = lo2 + KL_yo;

  tab[KTg][KTy][KTa][0][HI1] = hi1; tab[KTg][KTy][KTa][0][LO1] = lo1 + KL_GI;
  tab[KTg][KTy][KTu][0][HI1] = hi1; tab[KTg][KTy][KTu][0][LO1] = lo1 + KL_GI;
  tab[KTg][KTy][KTo][0][HI1] = hi1; tab[KTg][KTy][KTo][0][LO1] = lo1 + KL_GI;

  tab[KTg][KTy][KTa][0][HI2] = hi2; tab[KTg][KTy][KTa][0][LO2] = lo2 + KL_ya;
  tab[KTg][KTy][KTu][0][HI2] = hi2; tab[KTg][KTy][KTu][0][LO2] = lo2 + KL_yu;
  tab[KTg][KTy][KTo][0][HI2] = hi2; tab[KTg][KTy][KTo][0][LO2] = lo2 + KL_yo;

  tab[KTs][KTy][KTa][0][HI1] = hi1; tab[KTs][KTy][KTa][0][LO1] = lo1 + KL_SI;
  tab[KTs][KTy][KTu][0][HI1] = hi1; tab[KTs][KTy][KTu][0][LO1] = lo1 + KL_SI;
  tab[KTs][KTy][KTo][0][HI1] = hi1; tab[KTs][KTy][KTo][0][LO1] = lo1 + KL_SI;

  tab[KTs][KTy][KTa][0][HI2] = hi2; tab[KTs][KTy][KTa][0][LO2] = lo2 + KL_ya;
  tab[KTs][KTy][KTu][0][HI2] = hi2; tab[KTs][KTy][KTu][0][LO2] = lo2 + KL_yu;
  tab[KTs][KTy][KTo][0][HI2] = hi2; tab[KTs][KTy][KTo][0][LO2] = lo2 + KL_yo;

  tab[KTz][KTy][KTa][0][HI1] = hi1; tab[KTz][KTy][KTa][0][LO1] = lo1 + KL_ZI;
  tab[KTz][KTy][KTu][0][HI1] = hi1; tab[KTz][KTy][KTu][0][LO1] = lo1 + KL_ZI;
  tab[KTz][KTy][KTo][0][HI1] = hi1; tab[KTz][KTy][KTo][0][LO1] = lo1 + KL_ZI;

  tab[KTz][KTy][KTa][0][HI2] = hi2; tab[KTz][KTy][KTa][0][LO2] = lo2 + KL_ya;
  tab[KTz][KTy][KTu][0][HI2] = hi2; tab[KTz][KTy][KTu][0][LO2] = lo2 + KL_yu;
  tab[KTz][KTy][KTo][0][HI2] = hi2; tab[KTz][KTy][KTo][0][LO2] = lo2 + KL_yo;

  /*
   * Add ja, ju, jo -> zya, zyu, zyo:
   */

  tab[KTj][KTa][0][0][HI1] = hi1; tab[KTj][KTa][0][0][LO1] = lo1 + KL_ZI;
  tab[KTj][KTu][0][0][HI1] = hi1; tab[KTj][KTu][0][0][LO1] = lo1 + KL_ZI;
  tab[KTj][KTo][0][0][HI1] = hi1; tab[KTj][KTo][0][0][LO1] = lo1 + KL_ZI;

  tab[KTj][KTa][0][0][HI2] = hi2; tab[KTj][KTa][0][0][LO2] = lo2 + KL_ya;
  tab[KTj][KTu][0][0][HI2] = hi2; tab[KTj][KTu][0][0][LO2] = lo2 + KL_yu;
  tab[KTj][KTo][0][0][HI2] = hi2; tab[KTj][KTo][0][0][LO2] = lo2 + KL_yo;


  tab[KTt][KTy][KTa][0][HI1] = hi1; tab[KTt][KTy][KTa][0][LO1] = lo1 + KL_TI;
  tab[KTt][KTy][KTu][0][HI1] = hi1; tab[KTt][KTy][KTu][0][LO1] = lo1 + KL_TI;
  tab[KTt][KTy][KTo][0][HI1] = hi1; tab[KTt][KTy][KTo][0][LO1] = lo1 + KL_TI;

  tab[KTt][KTy][KTa][0][HI2] = hi2; tab[KTt][KTy][KTa][0][LO2] = lo2 + KL_ya;
  tab[KTt][KTy][KTu][0][HI2] = hi2; tab[KTt][KTy][KTu][0][LO2] = lo2 + KL_yu;
  tab[KTt][KTy][KTo][0][HI2] = hi2; tab[KTt][KTy][KTo][0][LO2] = lo2 + KL_yo;


  /*
   * Add cha -> tya, chu -> tyu, cho -> tyo:
   */
  tab[KTc][KTh][KTa][0][HI1] = hi1; tab[KTc][KTh][KTa][0][LO1] = lo1 + KL_TI;
  tab[KTc][KTh][KTu][0][HI1] = hi1; tab[KTc][KTh][KTu][0][LO1] = lo1 + KL_TI;
  tab[KTc][KTh][KTo][0][HI1] = hi1; tab[KTc][KTh][KTo][0][LO1] = lo1 + KL_TI;

  tab[KTc][KTh][KTa][0][HI2] = hi2; tab[KTc][KTh][KTa][0][LO2] = lo2 + KL_ya;
  tab[KTc][KTh][KTu][0][HI2] = hi2; tab[KTc][KTh][KTu][0][LO2] = lo2 + KL_yu;
  tab[KTc][KTh][KTo][0][HI2] = hi2; tab[KTc][KTh][KTo][0][LO2] = lo2 + KL_yo;


  tab[KTn][KTy][KTa][0][HI1] = hi1; tab[KTn][KTy][KTa][0][LO1] = lo1 + KL_NI;
  tab[KTn][KTy][KTu][0][HI1] = hi1; tab[KTn][KTy][KTu][0][LO1] = lo1 + KL_NI;
  tab[KTn][KTy][KTo][0][HI1] = hi1; tab[KTn][KTy][KTo][0][LO1] = lo1 + KL_NI;

  tab[KTn][KTy][KTa][0][HI2] = hi2; tab[KTn][KTy][KTa][0][LO2] = lo2 + KL_ya;
  tab[KTn][KTy][KTu][0][HI2] = hi2; tab[KTn][KTy][KTu][0][LO2] = lo2 + KL_yu;
  tab[KTn][KTy][KTo][0][HI2] = hi2; tab[KTn][KTy][KTo][0][LO2] = lo2 + KL_yo;

  tab[KTh][KTy][KTa][0][HI1] = hi1; tab[KTh][KTy][KTa][0][LO1] = lo1 + KL_HI;
  tab[KTh][KTy][KTu][0][HI1] = hi1; tab[KTh][KTy][KTu][0][LO1] = lo1 + KL_HI;
  tab[KTh][KTy][KTo][0][HI1] = hi1; tab[KTh][KTy][KTo][0][LO1] = lo1 + KL_HI;

  tab[KTh][KTy][KTa][0][HI2] = hi2; tab[KTh][KTy][KTa][0][LO2] = lo2 + KL_ya;
  tab[KTh][KTy][KTu][0][HI2] = hi2; tab[KTh][KTy][KTu][0][LO2] = lo2 + KL_yu;
  tab[KTh][KTy][KTo][0][HI2] = hi2; tab[KTh][KTy][KTo][0][LO2] = lo2 + KL_yo;

  tab[KTb][KTy][KTa][0][HI1] = hi1; tab[KTb][KTy][KTa][0][LO1] = lo1 + KL_BI;
  tab[KTb][KTy][KTu][0][HI1] = hi1; tab[KTb][KTy][KTu][0][LO1] = lo1 + KL_BI;
  tab[KTb][KTy][KTo][0][HI1] = hi1; tab[KTb][KTy][KTo][0][LO1] = lo1 + KL_BI;

  tab[KTb][KTy][KTa][0][HI2] = hi2; tab[KTb][KTy][KTa][0][LO2] = lo2 + KL_ya;
  tab[KTb][KTy][KTu][0][HI2] = hi2; tab[KTb][KTy][KTu][0][LO2] = lo2 + KL_yu;
  tab[KTb][KTy][KTo][0][HI2] = hi2; tab[KTb][KTy][KTo][0][LO2] = lo2 + KL_yo;

  tab[KTp][KTy][KTa][0][HI1] = hi1; tab[KTp][KTy][KTa][0][LO1] = lo1 + KL_PI;
  tab[KTp][KTy][KTu][0][HI1] = hi1; tab[KTp][KTy][KTu][0][LO1] = lo1 + KL_PI;
  tab[KTp][KTy][KTo][0][HI1] = hi1; tab[KTp][KTy][KTo][0][LO1] = lo1 + KL_PI;

  tab[KTp][KTy][KTa][0][HI2] = hi2; tab[KTp][KTy][KTa][0][LO2] = lo2 + KL_ya;
  tab[KTp][KTy][KTu][0][HI2] = hi2; tab[KTp][KTy][KTu][0][LO2] = lo2 + KL_yu;
  tab[KTp][KTy][KTo][0][HI2] = hi2; tab[KTp][KTy][KTo][0][LO2] = lo2 + KL_yo;

  tab[KTm][KTy][KTa][0][HI1] = hi1; tab[KTm][KTy][KTa][0][LO1] = lo1 + KL_MI;
  tab[KTm][KTy][KTu][0][HI1] = hi1; tab[KTm][KTy][KTu][0][LO1] = lo1 + KL_MI;
  tab[KTm][KTy][KTo][0][HI1] = hi1; tab[KTm][KTy][KTo][0][LO1] = lo1 + KL_MI;

  tab[KTm][KTy][KTa][0][HI2] = hi2; tab[KTm][KTy][KTa][0][LO2] = lo2 + KL_ya;
  tab[KTm][KTy][KTu][0][HI2] = hi2; tab[KTm][KTy][KTu][0][LO2] = lo2 + KL_yu;
  tab[KTm][KTy][KTo][0][HI2] = hi2; tab[KTm][KTy][KTo][0][LO2] = lo2 + KL_yo;

  tab[KTr][KTy][KTa][0][HI1] = hi1; tab[KTr][KTy][KTa][0][LO1] = lo1 + KL_RI;
  tab[KTr][KTy][KTu][0][HI1] = hi1; tab[KTr][KTy][KTu][0][LO1] = lo1 + KL_RI;
  tab[KTr][KTy][KTo][0][HI1] = hi1; tab[KTr][KTy][KTo][0][LO1] = lo1 + KL_RI;

  tab[KTr][KTy][KTa][0][HI2] = hi2; tab[KTr][KTy][KTa][0][LO2] = lo2 + KL_ya;
  tab[KTr][KTy][KTu][0][HI2] = hi2; tab[KTr][KTy][KTu][0][LO2] = lo2 + KL_yu;
  tab[KTr][KTy][KTo][0][HI2] = hi2; tab[KTr][KTy][KTo][0][LO2] = lo2 + KL_yo;


  return OK;
}


int
get_kana_index(str, index1, index2, index3, index4)
unsigned char *str;
unsigned int  *index1;
unsigned int  *index2;
unsigned int  *index3;
unsigned int  *index4;
{
  if (!str || !index1 || !index2 || !index3 || !index4)
    return OOPS;

  *index4 = kana_index_tab[(unsigned int)str[3]];
  *index3 = kana_index_tab[(unsigned int)str[2]];
  *index2 = kana_index_tab[(unsigned int)str[1]];
  *index1 = kana_index_tab[(unsigned int)str[0]];

  if (KTSize1 <= *index1)
    *index1 = 0;
  if (KTSize2 <= *index2)
    *index2 = 0;
  if (KTSize3 <= *index3)
    *index3 = 0;
  if (KTSize4 <= *index4)
    *index4 = 0;

#ifdef DORK
  *index1 = *index2 = *index3 = *index4 = 0;

  switch(STRLEN(str))
    {
    case 4:  *index4 = kana_index_tab[(unsigned int)str[3]];
    case 3:  *index3 = kana_index_tab[(unsigned int)str[2]];
    case 2:  *index2 = kana_index_tab[(unsigned int)str[1]];
    case 1:  *index1 = kana_index_tab[(unsigned int)str[0]];
    default:
      break;
    }

  if (KTSize1 <= *index1)
    {
    *index1 = 0;
    *index2 = 0;
    *index3 = 0;
    *index4 = 0;
    }
  if (KTSize2 <= *index2)
    {
    *index2 = 0;
    *index3 = 0;
    *index4 = 0;
    }
  if (KTSize3 <= *index3)
    {
    *index3 = 0;
    *index4 = 0;
    }
  if (KTSize4 <= *index4)
    {
    *index4 = 0;
    }
#endif

  return OK;
}


int
emit_ascii(strbuf, outfile)
unsigned char  strbuf[STRSIZE];
FILE          *outfile;
{
  unsigned int len;

  if (!strbuf || !outfile)
    return OOPS;

  if (!(len = STRLEN(strbuf)))
    return OK;

  if (len != fwrite((void *)strbuf, sizeof(char), len, outfile))
    return OOPS;

  
  return OK;
}

/*
 * This routine assumes that whatever is in the buffer
 * is ready to print.
 */
int
emit_kana(kana_tab, strbuf, outfile)
KanaTab       kana_tab;
unsigned char strbuf[STRSIZE];
FILE          *outfile;
{
  unsigned int  index1 = 0;
  unsigned int  index2 = 0;
  unsigned int  index3 = 0;
  unsigned int  index4 = 0;
  unsigned char hi, lo;

  if (!kana_tab || !strbuf || !outfile)
    return OOPS;

  if (!STRLEN(strbuf))
    return OK;

  /*
   * Special case:  if it's a space, throw it away.
   */
  if ((' ' == strbuf[0]) && !strbuf[1])
    return OK;

  if (get_kana_index(strbuf, &index1, &index2, &index3, &index4))
    return OOPS;

  /*
   * If it ain't in the table, dump it as ascii.
   */
  if (!index1 || !kana_tab[index1][index2][index3][index4][HI1])
    return emit_ascii(strbuf, outfile);

  /*
   * Otherwise, retrieve it and print it.
   */
  hi = kana_tab[index1][index2][index3][index4][HI1];
  lo = kana_tab[index1][index2][index3][index4][LO1];

  if (hi)
    {
    if (1 != fwrite((void *)&hi, sizeof(char), 1, outfile))
      return OOPS;
    if (1 != fwrite((void *)&lo, sizeof(char), 1, outfile))
      return OOPS;
    }
  else
    {
    /* Somebody is playing with our minds. */
    return OOPS;
    }

  /*
   * This may be a two-kana sequence:
   */
  hi = kana_tab[index1][index2][index3][index4][HI2];
  lo = kana_tab[index1][index2][index3][index4][LO2];

  if (hi)
    {
    if (1 != fwrite((void *)&hi, sizeof(char), 1, outfile))
      return OOPS;
    if (1 != fwrite((void *)&lo, sizeof(char), 1, outfile))
      return OOPS;
    }

  return OK;
}


#define emit_hiragana(s,o) emit_kana(hira_tab, (s), (o))
#define emit_katakana(s,o) emit_kana(kata_tab, (s), (o))


int
emit_halfkata(strbuf, outfile)
unsigned char strbuf[STRSIZE];
FILE          *outfile;
{
  int len;

  if (!strbuf || !outfile)
    return OOPS;

  len = STRLEN(strbuf);

  if (!len)
    return OK;

  return OK;
}


int
emit_hex(strbuf, outfile)
unsigned char  strbuf[STRSIZE];
FILE          *outfile;
{
  long kanji;
  unsigned char *tail;
  unsigned char hi, lo;

  if (!strbuf || !outfile)
    return OOPS;

  switch(STRLEN(strbuf))
    {
    case 0:
    case 1:
    case 2:
    case 3:
/*
      if (3 != fwrite(KO, sizeof(char), 3, outfile))
	return OOPS;
*/
      if (emit_ascii(strbuf, outfile))
	return OOPS;
/*
      if (3 != fwrite(KI, sizeof(char), 3, outfile))
	return OOPS;
*/
      break;

    case 4:
      if (!(kanji = STRTOL(strbuf, &tail, 16)))
	{
/*
	if (3 != fwrite(KO, sizeof(char), 3, outfile))
	  return OOPS;
*/
	if (emit_ascii(strbuf, outfile))
	  return OOPS;
/*
	if (3 != fwrite(KI, sizeof(char), 3, outfile))
	  return OOPS;
*/
	}

      hi = (unsigned char)(kanji >> 8);
      lo = (unsigned char)kanji;

      if (1 != fwrite((void *)&hi, sizeof(char), 1, outfile))
	return OOPS;
      if (1 != fwrite((void *)&lo, sizeof(char), 1, outfile))
	return OOPS;
      break;

    default:
      return OOPS;
      /*NOTREACHED*/
    }

  return OK;
}


int
unhex_mode(stat, outfile)
R2KStat *stat;
FILE    *outfile;
{
  if (!stat || !outfile)
    return OOPS;

  stat->mode = stat->pre_hex_mode;

/*
  if (ASCII_MODE == stat->mode)
    if (3 != fwrite(KO, sizeof(char), 3, outfile))
      return OOPS;
*/    
  return OK;
}


int
parse_kana(stat, kana_tab, outfile)
R2KStat *stat;
KanaTab kana_tab;
FILE    *outfile;
{
  unsigned int i;
  unsigned int orig_len;
  unsigned int index1 = 0;
  unsigned int index2 = 0;
  unsigned int index3 = 0;
  unsigned int index4 = 0;
  unsigned char space;
  unsigned char scratchbuf[STRSIZE];

  if (!stat || !kana_tab || !outfile)
    return OOPS;

  orig_len = STRLEN(stat->strbuf);
  for (i = orig_len; i < STRSIZE; i++)
    stat->strbuf[i] = 0x00;

  if (get_kana_index(stat->strbuf, &index1, &index2, &index3, &index4))
    return OOPS;

  /*
   * Is first character alone a kana?
   */
  if (index1 && kana_tab[index1][0][0][0][HI1])
    {
    scratchbuf[0] = stat->strbuf[1]; /* set aside 2nd char */
    scratchbuf[1] = stat->strbuf[2]; /* set aside 3rd char */
    scratchbuf[2] = stat->strbuf[3]; /* set aside 4th char */
    stat->strbuf[1] = 0x00;
    stat->strbuf[2] = 0x00;
    stat->strbuf[3] = 0x00;

    if (flush_buf(stat, outfile))
      return OOPS;

    stat->strbuf[0] = scratchbuf[0]; /* Retrieve 2nd char */
    stat->strbuf[1] = scratchbuf[1]; /* Retrieve 3rd char */
    stat->strbuf[2] = scratchbuf[2]; /* Retrieve 4th char */

    return parse_kana(stat, kana_tab, outfile);
    }
  
  /*
   * If not, how about the first doublet?
   */
  else if (index1 && index2 && kana_tab[index1][index2][0][0][HI1])
    {
    scratchbuf[0] = stat->strbuf[2]; /* set aside 3rd char */
    scratchbuf[1] = stat->strbuf[3]; /* set aside 4rd char */
    stat->strbuf[2] = 0x00;
    stat->strbuf[3] = 0x00;

    /*
     * Special case:  if the last char in the pattern
     * is a space, save it and prepend it to buffer after flushing.
     * This allows us to deal with 'n ' followed by ' wa '.
     */
    space = (' ' == stat->strbuf[1]) ? stat->strbuf[1] : 0x00;
      
    if (flush_buf(stat, outfile))
      return OOPS;

    if (space)
      {
      stat->strbuf[0] = space;
      stat->strbuf[1] = scratchbuf[0]; /* Retrieve 3rd char */
      stat->strbuf[2] = scratchbuf[1]; /* Retrieve 4th char */
      }
    else
      {
      stat->strbuf[0] = scratchbuf[0]; /* Retrieve 3rd char */
      stat->strbuf[1] = scratchbuf[1]; /* Retrieve 4th char */
      }

    return parse_kana(stat, kana_tab, outfile);
    }

  /* 
   * Then what about the first triplet?
   */
  else if (index1 && index2 && index3 && 
	   kana_tab[index1][index2][index3][0][HI1])
    {
    scratchbuf[0] = stat->strbuf[3]; /* set aside 4rd char */
    stat->strbuf[3] = 0x00;

    space = (' ' == stat->strbuf[2]) ? stat->strbuf[2] : 0x00;
      
    if (flush_buf(stat, outfile))
      return OOPS;

    if (space)
      {
      stat->strbuf[0] = space;
      stat->strbuf[1] = scratchbuf[0]; /* Retrieve 4th char */
      }
    else
      {
      stat->strbuf[0] = scratchbuf[0]; /* Retrieve 4th char */
      }
    }

  /* 
   * What about the whole quadruplet?
   */
  else if (index1 && index2 && index3 && index4 &&
	   kana_tab[index1][index2][index3][index4][HI1])
    {
    space = (' ' == stat->strbuf[3]) ? stat->strbuf[3] : 0x00;
      
    if (flush_buf(stat, outfile))
      return OOPS;

    if (space)
      stat->strbuf[0] = space;
    }

  /*
   * Ah, well, if we were maxed out on string space,
   * flush the first char and wait for the next one.
   */
  else if (KANA_LEN == orig_len)
    {
    /* Flush the first character out */
    scratchbuf[0] = stat->strbuf[1]; /* set aside 2nd char */
    scratchbuf[1] = stat->strbuf[2]; /* set aside 3rd char */
    scratchbuf[2] = stat->strbuf[3]; /* set aside 4th char */
    stat->strbuf[1] = 0x00;
    stat->strbuf[2] = 0x00;
    stat->strbuf[3] = 0x00;

    if (flush_buf(stat, outfile))
      return OOPS;

    stat->strbuf[0] = scratchbuf[0]; /* Retrieve 2nd char */
    stat->strbuf[1] = scratchbuf[1]; /* Retrieve 3rd char */
    stat->strbuf[2] = scratchbuf[2]; /* Retrieve 4th char */

    return OK;
    }

  return OK;
}


int
parse_buf(stat, outfile)
R2KStat *stat;
FILE    *outfile;
{
  unsigned int len;

  if (!stat || !outfile)
    return OOPS;

  if (!(len = STRLEN(stat->strbuf)))
    return OK;

  if (MAXSTRLEN < len)
    return OOPS;

  switch(stat->mode)
    {
    case HIRA_MODE:
      if (KANA_LEN < len) 
	return OOPS;
      if (parse_kana(stat, hira_tab, outfile))
	return OOPS;
      break;

    case KATA_MODE:
      if (KANA_LEN < len) 
	return OOPS;
      if (parse_kana(stat, kata_tab, outfile))
	return OOPS;
      break;

    case HALFK_MODE:
      if (flush_buf(stat, outfile))
	return OOPS;
      break;

    case HEX_MODE:
      if (4 == len)
	{
	if (flush_buf(stat, outfile))
	  return OOPS;
	if (unhex_mode(stat, outfile))
	  return OOPS;
	}
      else if (4 > len)
	return OK;
      else if (4 < len)
	return OOPS;
      break;

    default:
      if (flush_buf(stat, outfile))
	return OOPS;
      break;
    }

  return OK;
}


int
parse_char(character, stat, outfile)
unsigned char     character;
R2KStat          *stat;
FILE             *outfile;
{
  int len;

  if (!stat || !outfile)
    return OOPS;

  if (MAXSTRLEN < (len = STRLEN(stat->strbuf)))
    return OOPS;
  else
    {
    stat->strbuf[len] = character;
    if (parse_buf(stat, outfile))
      return OOPS;
    }

  return OK;
}


/*
 * This routine has to guarantee, if it returns OK,
 * that its stat->strbuf is null-filled.
 */
int
flush_buf(stat, outfile)
R2KStat *stat;
FILE    *outfile;
{
  if (!stat || !outfile)
    return OOPS;

  if (!STRLEN(stat->strbuf))
    return OK;

  switch (stat->mode)
    {
    case HIRA_MODE:
      if (emit_hiragana(stat->strbuf, outfile))
	return OOPS;
      break;

    case KATA_MODE:
      if (emit_katakana(stat->strbuf, outfile))
	return OOPS;
      break;
      
    case HALFK_MODE:
      if (emit_halfkata(stat->strbuf, outfile))
	return OOPS;
      break;

    case HEX_MODE:
      if (emit_hex(stat->strbuf, outfile))
	return OOPS;
      if (unhex_mode(stat, outfile))
	return OOPS;
      break;

    case ASCII_MODE:
      if (emit_ascii(stat->strbuf, outfile))
	return OOPS;
      break;

    case SET_MODE:
      stat->mode = stat->pre_set_mode;
      if (flush_buf(stat, outfile))
	return OOPS;
      stat->mode = SET_MODE;
      break;
      
    default:
      return OOPS;
      /*NOTREACHED*/
    }

  STRCLEAR(stat->strbuf);

  return OK;
}

int
set_mode(modechar, stat, outfile)
unsigned char     modechar;
R2KStat          *stat;
FILE             *outfile;
{
  if (!stat || !outfile)
    return OOPS;

  switch (modechar)
    {
    case 'h': 
      stat->mode         = HIRA_MODE;
      stat->pre_set_mode = HIRA_MODE;
/*
      if (3 != fwrite(KI, sizeof(char), 3, outfile))
	return OOPS;
*/
      break;

    case 'k':
      stat->mode         = KATA_MODE;
      stat->pre_set_mode = KATA_MODE;
/*
      if (3 != fwrite(KI, sizeof(char), 3, outfile))
	return OOPS;
*/
      break;

    case 'H':
      stat->mode         = HALFK_MODE;
      stat->pre_set_mode = HALFK_MODE;
/*
      if (3 != fwrite(KI, sizeof(char), 3, outfile))
	return OOPS;
*/
      break;

    case 'x':
      stat->mode         = HEX_MODE;
      if (stat->pre_set_mode != HEX_MODE)
	stat->pre_hex_mode = stat->pre_set_mode;
      stat->pre_set_mode = HEX_MODE;
/*
      if (3 != fwrite(KI, sizeof(char), 3, outfile))
	return OOPS;
*/
      break;

    case 'a':
      stat->mode         = ASCII_MODE;
      stat->pre_set_mode = ASCII_MODE;
/*
      if (3 != fwrite(KO, sizeof(char), 3, outfile))
	return OOPS;
*/
      break;

    case SET_MODE:
    default:
      stat->mode = stat->pre_set_mode;
      if (parse_char(MODESET, stat, outfile))
	return OOPS;
      if (parse_char(modechar, stat, outfile))
	return OOPS;
      break;
    }

  return OK;
}


int
r2k(roomaji, stat, outfile)
unsigned char  roomaji;
R2KStat       *stat;
FILE          *outfile;
{
  if (!stat || !outfile)
    return OOPS;

  if (MODESET == roomaji)
    if (SET_MODE != stat->mode)
      {
      if ((HIRA_MODE == stat->mode) || (KATA_MODE == stat->mode))
	{
	/* 
	 * Force remaining stuff in the buffer 
	 * to be parsed before being flushed.
	 * To do this, shove spaces all the way through it.
	 */
	register int j;

	for (j = 0; j < KANA_LEN; j++)
	  if (parse_char((unsigned char)' ', stat, outfile))
	    return OOPS;

	STRCLEAR(stat->strbuf);
	}

      stat->pre_set_mode = stat->mode;
      stat->mode = SET_MODE;
      return flush_buf(stat, outfile);
      }

  if (SET_MODE == stat->mode)
    return (set_mode(roomaji, stat, outfile));

  /*
   * So now we have a new victim.  Let's play.
   */

  if (parse_char(roomaji, stat, outfile))
    return OOPS;

  return OK;
}


#define USAGE1 "\n\nUsage:  "
#define USAGE2 "  <inputfile  >outputfile\n\n"
#define USAGE3 "Where:   inputfile  contains roomaji input\n"
#define USAGE4 "                    (see doc file for format)\n\n"
#define USAGE5 "        outputfile  receives Shift-JIS output\n"

int
usage(progname)
char *progname;
{
  if (!progname)
    return OOPS;

  (void)fwrite((void *)COPYRIGHT, sizeof(char), STRLEN(COPYRIGHT), stderr);
  (void)fwrite((void *)VERSION,   sizeof(char), STRLEN(VERSION),   stderr);
  (void)fwrite((void *)USAGE1,    sizeof(char), STRLEN(USAGE1),    stderr);
  (void)fwrite((void *)progname,  sizeof(char), STRLEN(progname),  stderr);
  (void)fwrite((void *)USAGE2,    sizeof(char), STRLEN(USAGE2),    stderr);
  (void)fwrite((void *)USAGE3,    sizeof(char), STRLEN(USAGE3),    stderr);
  (void)fwrite((void *)USAGE4,    sizeof(char), STRLEN(USAGE4),    stderr);
  (void)fwrite((void *)USAGE5,    sizeof(char), STRLEN(USAGE5),    stderr);

  return OK;
}


int 
main(argc, argv)
int   argc;
char *argv[];
{
  int     roomaji;
  R2KStat stat;
  void    exit();

  if (1 != argc)
    {
    if (usage(argv[0]))
      exit(-1);

    exit(0);
    }
  
  if (init_r2k_stat(&stat))
    exit(-2);

  if (init_hira_tab(hira_tab))		    
    exit(-3);

  if (init_kata_tab(kata_tab))		    
    exit(-4);

  if (init_kana_index_tab(kana_index_tab))		    
    exit(-5);

  while (EOF != (roomaji = getchar()))
    if (r2k((unsigned char)roomaji, &stat, stdout))
      {
      if (STRLEN(ERRSTR) != fwrite((void *)ERRSTR, sizeof(char), 
				   STRLEN(ERRSTR), stderr))
	exit(-6);
      exit(-7);
      }

  /*
   * Flush the buffer at EOF.
   * A mode change will do this.
   */
  if (r2k((unsigned char)MODESET, &stat, stdout))
    exit(-8);
  if (r2k((unsigned char)'a', &stat, stdout))
    exit(-8);

  exit(0);
  
  /* Shut up, lint: */
  /*NOTREACHED*/
  return 0;
}
