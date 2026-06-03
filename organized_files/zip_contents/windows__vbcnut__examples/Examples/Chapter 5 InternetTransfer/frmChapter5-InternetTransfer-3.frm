VERSION 5.00
Object = "{48E59290-9880-11CF-9754-00AA00C00908}#1.0#0"; "MSINET.OCX"
Begin VB.Form Form1 
   Caption         =   "Form1"
   ClientHeight    =   3195
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   4680
   LinkTopic       =   "Form1"
   ScaleHeight     =   3195
   ScaleWidth      =   4680
   StartUpPosition =   3  'Windows Default
   Begin InetCtlsObjects.Inet itcMain 
      Left            =   2040
      Top             =   1320
      _ExtentX        =   1005
      _ExtentY        =   1005
      _Version        =   393216
   End
   Begin VB.ListBox lstDir 
      Height          =   450
      Left            =   1740
      TabIndex        =   0
      Top             =   1380
      Width           =   1215
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

'For this example, create the following controls: _
    a ListBox Control named lstDir _
    an INet (Internet Transfer) Control named itcMain

Private sCurrentDir As String

Private Sub Form_Activate()
    Static bDoneAlready As Boolean
    
    'We only want this to run once. If the user _
        switches to another application while this one _
        is running, and then back to this one, the Activate _
        event will fire again.
    
    If bDoneAlready Then _
        Exit Sub
    
    DoEvents
    Me.itcMain.Protocol = icFTP
    Me.itcMain.RemoteHost = "ftp.ora.com"
    Screen.MousePointer = vbHourglass
    Me.itcMain.Execute , "DIR"
    bDoneAlready = True
End Sub

Private Sub Form_Load()
    Me.Caption = "Internet Transfer FTP"
End Sub

Private Sub Form_Resize()
    If Me.ScaleWidth < 360 Or Me.ScaleHeight < 360 Then _
        Exit Sub
    
    Me.lstDir.Move 120, 120, Me.ScaleWidth - 240, Me.ScaleHeight - 240
End Sub

Private Sub itcMain_StateChanged(ByVal State As Integer)
    Dim sChunk As String
    Dim sText As String
    
    Select Case State
        Case icResponseCompleted
            sText = ""
            Do
                sChunk = Me.itcMain.GetChunk(1024, icString)
                If Len(sChunk) = 0 Then _
                    Exit Do
                sText = sText & sChunk
            Loop
            LoadList sText
    End Select
End Sub

Private Sub lstDir_DblClick()
    Dim bDir As Boolean
    Dim sFileName As String
    
    If Me.itcMain.StillExecuting Then
        MsgBox "A request is still processing.", vbExclamation
        Exit Sub
    End If
    
    Select Case Me.lstDir.Text
        Case "./"
            'Current Directory - Do nothing
            bDir = True
        Case "../"
            'Previous directory
            If Trim$(sCurrentDir) <> "" Then
                If InStr(Left(sCurrentDir, Len(sCurrentDir) - 1), "/") = 0 Then
                    sCurrentDir = ""
                Else
                    sCurrentDir = Left$(sCurrentDir, InStrRev(Left(sCurrentDir, Len(sCurrentDir) - 1), "/"))
                End If
            End If
            bDir = True
        Case Else
            If Mid$(Me.lstDir.Text, Len(Me.lstDir.Text), 1) = "/" Then
                'Directory
                sCurrentDir = sCurrentDir & Me.lstDir.Text
                bDir = True
            Else
                'File
            End If
    End Select
    
    Screen.MousePointer = vbHourglass
    If bDir Then
        Me.lstDir.Clear
        Me.itcMain.Execute , "DIR " & sCurrentDir
    Else
        sFileName = "C:\Temp\" & Me.lstDir.Text
        If Dir(sFileName) <> "" Then _
            Kill sFileName
        Me.itcMain.Execute , "GET " & sCurrentDir & Me.lstDir.Text & " " & sFileName
        Screen.MousePointer = vbDefault
        MsgBox sFileName & " Saved"
    End If
End Sub

Private Sub LoadList(sDir As String)
    Dim lCtr As Long
    Dim sContents() As String
    
    sContents() = Split(sDir, vbCrLf)
    For lCtr = 0 To UBound(sContents) - 1
        If sContents(lCtr) <> "" Then
            Me.lstDir.AddItem sContents(lCtr), lCtr
        End If
    Next lCtr
    
    If Me.lstDir.ListCount = 0 Then
        Me.lstDir.AddItem "../"
    End If
    
    Screen.MousePointer = vbDefault
    
    If sCurrentDir = "" Then
        MsgBox "Changed to Root directory"
    Else
        MsgBox "Changed to directory: " & sCurrentDir
    End If
End Sub
