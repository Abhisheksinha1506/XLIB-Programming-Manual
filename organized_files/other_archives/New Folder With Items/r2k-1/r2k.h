/*
 * r2k (roomaji to kanji) Copyright (c) 1993 John Flanagan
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

#define VERSION   "Version:  0.7 (beta)"

#ifdef AMIGA
#define COPYRIGHT "r2k (roomaji to kanji) Copyright \251 1993 John Flanagan"
#else 
#define COPYRIGHT "r2k (roomaji to kanji) Copyright (c) 1993 John Flanagan"
#endif


#define OK     0
#define OOPS   1

#define ERRSTR "r2k:  ERROR!\n"

#define MAXSTRLEN 4
#define STRSIZE (MAXSTRLEN+1)

#define STRLEN(s)       strlen((char *)(s))
#define STRTOL(a, b, c) strtol((char *)(a), (char **)(b), (c))

#define STRCLEAR(s) {register int i; for(i=0; i<STRSIZE; i++) s[i] = 0;}

#define MODESET '\\'

#define KI_NEW      "\033$B"
#define KO_NEW      "\033(J"
#define KI_OLD      "\033$@"
#define KO_OLD      "\033(J"
#define KI_NEC      "\033K"
#define KO_NEC      "\033H"

#define KI (void *)KI_NEW
#define KO (void *)KO_NEW

#define PUNC_ROW  ((unsigned char)0x81)
#define PUNC_COL  ((unsigned char)0x40)
#define HIRA_ROW  ((unsigned char)0x82)
#define HIRA_COL  ((unsigned char)0x9f)
#define KATA_ROW  ((unsigned char)0x83)
#define KATA_COL  ((unsigned char)0x40)

typedef enum
  {
  HIRA_MODE,
  KATA_MODE,
  HALFK_MODE,
  HEX_MODE,
  ASCII_MODE,
  SET_MODE
  } InputMode;

#define DEFAULT_MODE HIRA_MODE

typedef enum
  {
  PTnull,
  PTcomma,
  PTperiod,
  PTstar,
  PTdash,
  PTtilde,
  PTbacktick,
  PTtick,
  PTYen,
  PTtotal
  } PuncTabIndex;

#define PTSize1 (PTtotal)

typedef unsigned char PuncTab[PTSize1][4];

/*
 * Definitions for the input keys (roomaji) which are recognized
 * in kana mode:
 */
typedef enum
  {
  KTnull,
  /* 
   * The following can be in positions 1, 2, 3 or 4
   */
  KTspace, 
  KTSize4,
  /* 
   * The following can be in positions 1, 2 or 3
   */
  KTa, KTi, KTu, KTe, KTo, 
  KTSize3,
  /* 
   * The following can be in positions 1 and 2 only
   */
  KTA, 
  KTy, KTw, KTs, KTt, KTh, KTk,
  KTslash,
  KTSize2,
  /* 
   * The remainder can be in position 1 only
   */
  KTE, KTO, KTW, KTN,
  KTg, KTz, KTj, KTd, KTn, KTb, KTp, KTm, KTr, KT_, KTf, KTv, KTc,
  /*
   * Below here it's just some basic punctuation.
   */
  KTcomma, KTperiod, KTstar, KTdash, KTtilde, KTbacktick, KTtick, KTY,
  KTSize1
  } KanaTabIndex;

typedef unsigned char KanaTab[KTSize1][KTSize2][KTSize3][KTSize4][4];

#define KANA_LEN 4  /* = Number of table indices - 1, 
		     * = max input pattern length.
		     */

#define KITSize 256

typedef unsigned int KanaIndexTab[KITSize];

#define HI1 0
#define LO1 1
#define HI2 2
#define LO2 3

typedef enum
  {
  PL_space, PL_comma, PL_period, PL_ecomma, PL_eperiod, 
  PL_dot, PL_colon, PL_semicolon, PL_question, PL_bang,
  PL_edquote, PL_vperiod, PL_erquote, PL_elquote, PL_umlaut,
  PL_circumflex, PL_overscore, PL_underscore,
  PL_M1, PL_M2, PL_M3, PL_M4, PL_M5, PL_M6, PL_M7, PL_M8, PL_M9, PL_M10,
  PL_dash, PL_hyphen, PL_slash, PL_backslash, PL_tilde, PL_dpipe, PL_pipe,
  PL_ellipsis, PL_ddot, PL_iapostrophe, PL_apostrophe, PL_idapostrophe,
  PL_dapostrophe,
  PL_lparen, PL_rparen, PL_lbracket2, PL_rbracket2, PL_lbracket, PL_rbracket,
  PL_lbrace, PL_tbrace, PL_lbra, PL_lket, PL_ldbra, PL_ldket,
  PL_lquote, PL_rquote, PL_ldquote, PL_rdquote, PL_lbracket3, PL_rbracket3,
  PL_plus, PL_minus, PL_plusminus, PL_multiply, 
  PL_127,
  PL_divide, 
  PL_equal, PL_notequal, PL_lthan, PL_gthan, PL_lequal, PL_gequal,
  PL_infinity, PL_therefore, PL_male, PL_female, PL_degree,
  PL_thicktick, PL_thickdtick, PL_degreec, PL_yen, PL_dollar, PL_cent,
  PL_poundsterling, PL_percent, PL_pound, PL_ampersand, PL_asterisk,
  PL_at, PL_section, PL_star, PL_darkstar, PL_circle, PL_darkcircle,
  PL_dcircle, PL_diamond,
  PL_total
  } PuncLo;

typedef enum
  {
  HL_a,  HL_A,  HL_i,  HL_I,  HL_u,  HL_U,  HL_e,  HL_E,  HL_o,  HL_O,  
  HL_KA, HL_GA, HL_KI, HL_GI, HL_KU, HL_GU, HL_KE, HL_GE, HL_KO, HL_GO, 
  HL_SA, HL_ZA, HL_SI, HL_ZI, HL_SU, HL_ZU, HL_SE, HL_ZE, HL_SO, HL_ZO, 
  HL_TA, HL_DA, HL_TI, HL_DI, HL_tu, HL_TU, HL_DU, HL_TE, HL_DE, HL_TO, 
  HL_DO, HL_NA, HL_NI, HL_NU, HL_NE, HL_NO, HL_HA, HL_BA, HL_PA, HL_HI,
  HL_BI, HL_PI, HL_HU, HL_BU, HL_PU, HL_HE, HL_BE, HL_PE, HL_HO, HL_BO,
  HL_PO, HL_MA, HL_MI, HL_MU, HL_ME, HL_MO, HL_ya, HL_YA, HL_yu, HL_YU,
  HL_yo, HL_YO, HL_RA, HL_RI, HL_RU, HL_RE, HL_RO, HL_wa, HL_WA, HL_WI,
  HL_WE, HL_WO, HL_N,
  HL_total
  } HiraLo;

typedef enum
  {
  KL_a,  KL_A,  KL_i,  KL_I,  KL_u,  KL_U,  KL_e,  KL_E,  KL_o,  KL_O,  
  KL_KA, KL_GA, KL_KI, KL_GI, KL_KU, KL_GU, KL_KE, KL_GE, KL_KO, KL_GO, 
  KL_SA, KL_ZA, KL_SI, KL_ZI, KL_SU, KL_ZU, KL_SE, KL_ZE, KL_SO, KL_ZO, 
  KL_TA, KL_DA, KL_TI, KL_DI, KL_tu, KL_TU, KL_DU, KL_TE, KL_DE, KL_TO, 
  KL_DO, KL_NA, KL_NI, KL_NU, KL_NE, KL_NO, KL_HA, KL_BA, KL_PA, KL_HI,
  KL_BI, KL_PI, KL_HU, KL_BU, KL_PU, KL_HE, KL_BE, KL_PE, KL_HO, KL_BO,
  KL_PO, KL_MA, KL_MI, KL_MU, 
                          KL_127,
                              KL_ME, KL_MO, KL_ya, KL_YA, KL_yu, KL_YU,
  KL_yo, KL_YO, KL_RA, KL_RI, KL_RU, KL_RE, KL_RO, KL_wa, KL_WA, KL_WI,
  KL_WE, KL_WO, KL_N,  KL_VU, KL_ka, KL_ke,
  KL_total
  } KataLo;

typedef struct
  {
  InputMode     mode;
  InputMode     pre_set_mode;
  InputMode     pre_hex_mode;
  unsigned char strbuf[STRSIZE];
  } R2KStat;


