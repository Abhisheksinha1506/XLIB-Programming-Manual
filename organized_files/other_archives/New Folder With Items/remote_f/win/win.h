/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/*
 * win.h
 *
 * Definitions used by "remote file" modules.
 */

/*
 * Macros
 */
#define MAX_STR         128

/*
 * Define MSC 7.0 windows.h macros and typedefs if using MSC 6.0.
 */
#if (_MSC_VER <= 600)
#define HINSTANCE       HANDLE
#define WINAPI          _far _pascal
#define CALLBACK        _far _pascal
typedef unsigned int    UINT;
typedef UINT            WPARAM;
typedef LONG            LPARAM;
typedef LONG            LRESULT;
#endif

/*
 * Global variables
 */
extern HWND             hwnd;
extern BOOL             BackgroundThread;
extern char             AppName[];
extern unsigned int     threads;
extern HWND             hwndRemoteDlg;
extern int              OutLines;

/*
 * Global functions
 */
extern int PASCAL       WinMain (HANDLE, HANDLE, LPSTR, int);
extern BOOL             InitApplication (HANDLE);
extern BOOL             InitInstance (HANDLE, int);
extern long WINAPI      MainWndProc (HWND, unsigned, WPARAM, LPARAM);
extern BOOL CALLBACK    RemoteDlgProc (HWND, UINT, WPARAM, LPARAM);
extern int              ServerListen (LPSTR);
extern int              SendFileToServer (LPSTR, LPSTR, LPSTR);


/*    Used for util.c
				*/

#define ERROR_CHECK(status, text) \
        if (status != error_status_ok) error_exit (status, text)

extern void             error_exit (error_status_t, LPSTR);
extern void             MsgBox (LPSTR msg);
extern int              printf (const char *, ...);
