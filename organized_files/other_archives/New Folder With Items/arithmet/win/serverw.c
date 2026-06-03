/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/****************************************************************************

    PROGRAM: serverw..c

    PURPOSE: Windows front end for a PC-DCE Server application.

    FUNCTIONS:

        WinMain() - calls initialization function, processes dialog box messages
        ArithDlgProc() - processes messages for the "arith" dialog box

   (C) Copyright Gradient Technologies, Inc.. 1994.  All rights reserved.

   You have a royalty-free right to use, modify, reproduce and
   distribute this Sample Application in any manner you see useful,
   provided that you agree that Gradient has no warranty obligations or
   liability for any files that are modified.

****************************************************************************/

#include "windows.h"                /* required for all Windows applications */
#include <string.h>
#include <errno.h>
#include <io.h>
#include <pthread.h>
#include <dce/rpc.h>
#include <dce/pcdce.h>
#include "win.h"
#include "dialogs.h"

HINSTANCE hinst;                /* program instance handle*/
HWND hwnd;                      /* main window handle */
HWND hwndArithDlg;              /* dialog window handle */

char AppName[] = "Arithmetic Server";
char ClassName[] = "gsWClass";
char MainWinCaption[MAX_STR];

char server_name[MAX_STR];      /* CDS name of server */
BOOL BackgroundThread = FALSE;  /* RPC thread active flag */
int OutLines;                   /* scroll control */

static char server_name_dflt[] = "/.:/sample/arithmetic";
static FARPROC lpfnArithDlgProc;
static char TaskName[MAX_STR];
static void shutdown(void);

/*
 * Main Windows procedure
 */
int PASCAL WinMain (
    HINSTANCE   hInstance,
    HINSTANCE   hPrevInstance,
    LPSTR       lpCmdLine,
    int         nCmdShow)
{
    MSG         msg;

    if (!hPrevInstance)
        if (!InitApplication (hInstance))
            return FALSE;

    if (!InitInstance(hInstance, nCmdShow))
        return FALSE;

    for (;;) {
        while (PeekMessage (&msg, (HWND)NULL, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT)
                return TRUE;

            if (!IsDialogMessage (hwndArithDlg, &msg)) {
                TranslateMessage (&msg);
                DispatchMessage (&msg);
            }
        }

        if (BackgroundThread)
            pthread_yield ();
        else
            WaitMessage ();
    }
}

/*
 * Initialize window data and register window.
 */
BOOL InitApplication (
    HINSTANCE   hInstance)
{
    WNDCLASS    wc;

    wc.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;
    wc.lpfnWndProc = MainWndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon(hInstance, "arith_icon");
    wc.hCursor = LoadCursor((HINSTANCE)NULL, IDC_ARROW);
    wc.hbrBackground = GetStockObject(WHITE_BRUSH); 
    wc.lpszMenuName =  "ArithmeticServerMenu";
    wc.lpszClassName = ClassName;

    return (RegisterClass(&wc));
}

/*
 * Save window handle, create main window, initialize DCE,
 * and create Arithmetic dialog window.
 */
BOOL InitInstance (
    HINSTANCE   hInstance,
    int         nCmdShow)
{

    hinst = hInstance;

    hwnd = CreateWindow (ClassName, AppName, WS_OVERLAPPEDWINDOW,
                CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
                (HWND)NULL, (HMENU)NULL, hInstance, NULL);

    if (!hwnd)
        return FALSE;

    /*
     * Initialize DCE
     */
    wsprintf (TaskName, "%s Task %d", (LPSTR) AppName, GetCurrentTask ());
    if (DCETaskInit (TaskName, 0, NULL) == -1)
        return FALSE;

    ShowWindow (hwnd, SW_HIDE);
    UpdateWindow (hwnd);

    lpfnArithDlgProc = MakeProcInstance (ArithDlgProc, hinst);
    if (!lpfnArithDlgProc)
        return FALSE;

    hwndArithDlg = CreateDialog (hinst, MAKEINTRESOURCE (ID_ARITH_SERVER),
                                 hwnd, lpfnArithDlgProc);
    if (!hwndArithDlg)
        return FALSE;

    SetClassWord(hwndArithDlg, GCW_HICON, LoadIcon(hinst, "arith_icon"));

    ShowWindow (hwndArithDlg, SW_SHOW);
    UpdateWindow (hwndArithDlg);

    return TRUE;
}

/*
 * Process messages for the main window.
 * Release the DCE task context when the window is destroyed.
 */
LRESULT CALLBACK MainWndProc(
    HWND        hWnd,
    UINT        message,
    WPARAM      wParam,
    LPARAM      lParam)
{

    switch (message) {

        case WM_CREATE:
            break;

        case WM_DESTROY:
            /*
             * Release DCE task context
             */
            DCETaskDestroy ();
            PostQuitMessage (0);
            break;

        default:
            return (DefWindowProc (hWnd, message, wParam, lParam));
    }

    return ((LRESULT)NULL);
}


/*
 * Process messages for the Arithmetic dialog window.
 * Create a thread to perform the actual DCE calls.
 */
BOOL CALLBACK ArithDlgProc (
    HWND        hDlg,
    UINT        msg,
    WPARAM      wParam,
    LPARAM      lParam)
{
    FARPROC     lpProcAbout;
    pthread_t   as_thread;      /* Arithmetic server thread */
    pthread_t   shutdown_thread;
    unsigned32  status;

    switch (msg) {

        case WM_INITDIALOG:
            SetDlgItemText (hDlg, ID_SERVER_NAME, server_name_dflt);
            SetFocus (GetDlgItem(hDlg, ID_SERVER_NAME));
            return TRUE;

        case WM_COMMAND:
            switch (wParam) {
                case IDOK:

                    if (BackgroundThread)
                        return TRUE;

                    GetDlgItemText (hDlg, ID_SERVER_NAME, server_name, MAX_STR);
                    if (!strlen(server_name)) {
                        MsgBox ("Please enter the server name");
                        SetFocus (GetDlgItem(hDlg, ID_SERVER_NAME));
                        return TRUE;
                    }

                       /*
                     * Clear the output window.
                     */
                    SendDlgItemMessage (hDlg, ID_STATUS, LB_RESETCONTENT,
                        0, 0);
                    OutLines = 0;

                    /*
                     * Start the background thread to run the ServerListen
                     * routine, passing it the server name to export.
                     * Detach the thread since we don't need to join it.
                     */

                    BackgroundThread = TRUE;
                    pthread_create (&as_thread, pthread_attr_default,
                            (pthread_startroutine_t) ServerListen,
                            &server_name);
                    pthread_detach (&as_thread);
                    return TRUE;

                case IDCANCEL:
                    if (BackgroundThread == TRUE)
                    {
                        pthread_create (&shutdown_thread, pthread_attr_default,
                                 shutdown,
                                NULL);
                        pthread_detach (&shutdown_thread);
                    }
                    else
                    {
                            EndDialog (hDlg, 0);
                            PostMessage (hwnd, WM_DESTROY, 0, 0);
                    }
                        
                    return TRUE;

                default:
                    break;
            }
        default:
            break;
    }

    return FALSE;
}

static void shutdown(void)
{
    error_status_t status;

    rpc_mgmt_stop_server_listening( (rpc_binding_handle_t)NULL, &status);
}
