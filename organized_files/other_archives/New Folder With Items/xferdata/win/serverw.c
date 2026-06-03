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

    PROGRAM: serverw.c

    PURPOSE: Bare bones Windows front end for a PC-DCE application that uses
        a simple modeless Dialog Box.

    FUNCTIONS:

        WinMain() - calls initialization function, processes dialog box
        messages
        XferDlgProc() - processes messages for the "Remote File" dialog box

   (C) Copyright Gradient Technologies, Inc.. 1994.  All rights reserved.

   You have a royalty-free right to use, modify, reproduce and
   distribute this Sample Application in any manner you see useful,
   provided that you agree that Gradient has no warranty obligations or
   liability for any files that are modified.

*****************************************************************************/

#include <windows.h>                /* required for all Windows apps        */
#include <pthread.h>                /* dce include for threads              */
#include <dce/rpc.h>                /* dce RPC include file                 */
#include <dce/pcdce.h>              /* required for all PC-DCE apps         */
#include "win.h"                    /* PC-DCE utility for this application  */
#include "dialogs.h"                /* include file generated w/dialog box  */

HINSTANCE hinst;                    /* program instance handle              */
HWND hwnd;                          /* main window handle                   */
HWND hwndXferDlg;                   /* dialog window handle                 */
 
char AppName[] = "Xfer Server";     /* name used within the application     */
char ClassName[] = "gsWClass";      /* class of main (hidden) window        */
char MainWinCaption[MAX_STR];

char server_name[MAX_STR];          /* CDS name of server                   */
BOOL BackgroundThread = FALSE;      /* RPC thread active flag               */
int OutLines;                       /* scroll control specific to this app  */

static FARPROC lpfnXferDlgProc;     /* pointer to the remote dialog function*/
static char TaskName[MAX_STR];      /* name used for DCETaskInit            */
static void shutdown(void);         /* function to stop this DCE server     */

/***************************************************************************

    FUNCTION: WinMain(HANDLE, HANDLE, LPSTR, int)

    PURPOSE: calls initialization function, processes message loop

    COMMENTS:

        Windows recognizes this function by name as the initial entry point 
        for the program.  This function calls the application initialization 
        routine, if no other instance of the program is running, and always 
        calls the instance initialization routine.  It then executes a message 
        retrieval and dispatch loop that is the top-level control structure 
        for the remainder of execution.  The loop is terminated when a WM_QUIT 
        message is received.
*****************************************************************************/

int PASCAL WinMain (
    HINSTANCE   hInstance,                  /* current instance             */
    HINSTANCE   hPrevInstance,              /* previous instance            */
    LPSTR       lpCmdLine,                  /* command line                 */
    int         nCmdShow)                   /* show-window type (open/icon) */
{
    MSG         msg;                        /* message                      */

    if (!hPrevInstance)                     /* Other instances of app?      */
        if (!InitApplication(hInstance))    /* Initialize shared things     */
            return FALSE;                   /* Exits if it can't initialize */

    if (!InitInstance(hInstance, nCmdShow)) /* perform initializations that */
        return FALSE;                       /* apply to a specific instance */

    /* Acquire and dispatch messages until a WM_QUIT message is received.   */
    /* PC-DCE uses PeekMessage over the typical GetMessage                  */
    for (;;) {
        while (PeekMessage (&msg,           /* message structure            */
                 (HWND)NULL,                /* handle of window rx'ing msg  */
                 0,                         /* lowest message to examine    */
                 0,                         /* highest message to examine   */
                 PM_REMOVE))
            {
            if (msg.message == WM_QUIT)     /* terminate application        */
                return TRUE;

            if (!IsDialogMessage (hwndXferDlg, &msg)) {
                TranslateMessage (&msg);    /* Translates virtual key codes */
                DispatchMessage (&msg);     /* Dispatches message to window */
            }
        }

        if (BackgroundThread)               /* listen thread running now    */
            pthread_yield ();               /* this thread will yield       */
        else
            WaitMessage ();
    }
}

/****************************************************************************

    FUNCTION: InitApplication(HANDLE)

    PURPOSE: Initializes window data and registers window class

    COMMENTS:

        This function is called at initialization time only if no other 
        instances of the application are running.  This function performs 
        initialization tasks that can be done once for any number of running 
        instances.  
*****************************************************************************/

BOOL InitApplication (
    HINSTANCE   hInstance)                  /* current instance             */ 
{
    WNDCLASS    wc;

    wc.style = CS_HREDRAW | CS_VREDRAW | CS_DBLCLKS;    /* Class style(s)   */
    wc.lpfnWndProc = MainWndProc;           /* Function to retrieve messages*/
                                            /* for windows of this class.   */
    wc.cbClsExtra = 0;                      /* No per-class extra data.     */
    wc.cbWndExtra = 0;                      /* No per-window extra data.    */
    wc.hInstance = hInstance;               /* App that owns the class.     */
    wc.hIcon = LoadIcon(hInstance, "xd_icon");
    wc.hCursor = LoadCursor((HINSTANCE)NULL, IDC_ARROW);
    wc.hbrBackground = GetStockObject(WHITE_BRUSH); 
    wc.lpszMenuName =  "XferServerMenu";    /* Name of menu resource in .RC */
    wc.lpszClassName = ClassName;           /* Name used in CreateWindow.   */

    return (RegisterClass(&wc));            /* Register the window class and*/
                                            /* return success/failure code. */

}

/****************************************************************************

    FUNCTION:  InitInstance(HANDLE, int)

    PURPOSE:  Saves instance handle and creates main window

    COMMENTS:  Save window handle, create main window, initialize DCE,
         and create the Xfer dialog window.                                    
*****************************************************************************/

BOOL InitInstance (
    HINSTANCE       hInstance,              /* Current instance identifier. */
    int             nCmdShow)               /* Param for 1st ShowWindow().  */
{

    hinst = hInstance;

                    /* Create a main window for this application instance.  */
    hwnd = CreateWindow (ClassName, AppName, WS_OVERLAPPEDWINDOW,
                CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
                (HWND)NULL, (HMENU)NULL, hInstance, NULL);

    if (!hwnd)                              /* If window can't be created,  */
        return FALSE;                       /* return failure               */

                                            /* Initialize DCE               */
    wsprintf (TaskName, "%s Task %d", (LPSTR) AppName, GetCurrentTask ());
    if (DCETaskInit (TaskName, 0, NULL) == -1)
        return FALSE;

    ShowWindow (hwnd, SW_HIDE);             /* make main invisible,not used */
    UpdateWindow (hwnd);                    /* update its client area       */

                                            /* XferDlgProc instance addr  */
    lpfnXferDlgProc = MakeProcInstance (XferDlgProc, hinst);
    if (!lpfnXferDlgProc)
        return FALSE;
                                            /* create the only (visible)    */
                                            /* window here, the dialog box  */
    hwndXferDlg = CreateDialog (hinst, MAKEINTRESOURCE (ID_XFER_SERVER),
                                 hwnd, lpfnXferDlgProc);
    if (!hwndXferDlg)                      /* check that it was created   */
        return FALSE;
                                            /* attach the icon resource     */
    SetClassWord(hwndXferDlg, GCW_HICON, LoadIcon(hinst, "xd_icon"));

    ShowWindow (hwndXferDlg, SW_SHOW);     /* show the dialog box         */
    UpdateWindow (hwndXferDlg);            /* make the dialog box visible */

    return TRUE;
}

/****************************************************************************

    FUNCTION: MainWndProc(HWND, UINT, WPARAM, LPARAM)

    PURPOSE:  Processes messages

    MESSAGES:

        WM_COMMAND    - application menu (About dialog box)
        WM_DESTROY    - destroy window

    COMMENTS:   To process messages for the main window.
         Release the DCE task context when the window is destroyed.        
*****************************************************************************/

LRESULT CALLBACK MainWndProc(
HWND hWnd,                                  /* window handle                */
UINT message,                               /* type of message              */
WPARAM wParam,                              /* additional information       */
LPARAM lParam)                              /* additional information       */
{

    switch (message) {

        case WM_CREATE:
            break;

        case WM_DESTROY:                    /* msg: window being destroyed  */
            DCETaskDestroy ();              /* Release DCE task context     */
            PostQuitMessage (0);
            break;

        default:                            /* Passes it on if unproccessed */
            return (DefWindowProc (hWnd, message, wParam, lParam));
    }

    return ((LRESULT)NULL);
}


/****************************************************************************

    FUNCTION: XferDlgProc(HWND, unsigned, WORD, LONG)

    PURPOSE:  Processes messages for "Remote" dialog box

    MESSAGES:

        WM_INITDIALOG - initialize dialog box
        WM_COMMAND    - Input received

    COMMENTS: Process messages for the Xfer dialog window.
         Create a thread to perform the actual DCE calls.
*****************************************************************************/

BOOL CALLBACK XferDlgProc (
    HWND        hDlg,                     /* window handle of the dialog    */
    UINT        msg,                      /* type of message                */
    WPARAM      wParam,                   /* message-specific information   */
    LPARAM      lParam)
{
    pthread_t   gs_thread;                /* remote server listening thread */
    pthread_t   shutdown_thread;          /* thread to kill the listener    */
    BOOL        Translated;               /* variable for error flag        */
    unsigned32  status;

    switch (msg) {

        case WM_INITDIALOG:               /* message: initialize dialog box */
            return TRUE;

        case WM_COMMAND:                  /* message: received a command    */
            switch (wParam) {
                case IDOK:                /* "OK" button selected?          */
                    if (BackgroundThread) /* is the server already listening*/
                        return TRUE;

                                          /* Clear the output window.       */
                    SendDlgItemMessage (hDlg, ID_STATUS, LB_RESETCONTENT,
                        0, 0);
                    OutLines = 0;

                    /*
                     * Start the background thread to run the ServerListen
                     * routine, passing it the server name to export.       */
                    BackgroundThread = TRUE;    /* set flag for listener    */
                                                /* create thread attribute  */
                    pthread_attr_create(&pthread_attr_default);
                                                /* bump up the thread stack */
                    pthread_attr_setstacksize(&pthread_attr_default, 32000L);
                                                /* create thread,pass server*/
                                                /* in server code           */
                    pthread_create (&gs_thread, pthread_attr_default,
                            (pthread_startroutine_t) ServerListen,
                            &server_name);
                    pthread_detach (&gs_thread); /* Detach the thread since */
                                                 /* we don't need to join it*/
                    return TRUE;

                case IDCANCEL:                   /* cancel button selected  */
                    if (BackgroundThread == TRUE)
                    {                            /* new thread to shutdown  */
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

static void shutdown(void)                    /* function to stop listener  */
{
    error_status_t status;

    rpc_mgmt_stop_server_listening( (rpc_binding_handle_t)NULL, &status);
}
