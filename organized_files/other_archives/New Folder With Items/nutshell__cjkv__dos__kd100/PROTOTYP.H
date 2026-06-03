/* Function prototypes for KD */
/* Izumi Ohzawa, 1-19-90 */

/* From KD.C */

/* From SCRNCTL.C */
void Toggle_Cursor(void);
void Clear_Box(int, int, int, int);
void Reset_Term_State(void);
void Expand_Tab(void);
void Set_Scroll_Area(int, int, int, int);
void Scroll(int, int);
void Back_Space(void);
void Do_CR(void);
void Do_LF(void);
void New_line(void);
void Cursor_Up(int);
void Cursor_Down(int);
void Cursor_Left(void);
void Cursor_Right(void);
void Cursor_Moveto(int, int);
void Save_Cursor(void);
void Restore_Cursor(void);
void Done_EscSeq(void);
void Parse_Esc_Seq(int);
int  Process_One_Input(int);

/* From KJIS.C */
int  Read_kjfont(char *);
int  jis2index(unsigned int);
void OutKanji(int);
void Show_Char(unsigned int);

/* From GINIT.C */
void Tamper_BIOS_data(void);
void Restore_BIOS_data(void);
void Clear_All(void);
int  Initialize_Graphics(char *);
int  Exit_Cleanup(void);

/* From READ-INI.C */
int Read_Ini_File(char *);
