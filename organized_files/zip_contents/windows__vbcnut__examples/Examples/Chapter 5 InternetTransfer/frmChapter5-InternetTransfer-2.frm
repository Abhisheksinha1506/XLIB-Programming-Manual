VERSION 5.00
Object = "{48E59290-9880-11CF-9754-00AA00C00908}#1.0#0"; "MSINET.OCX"
Object = "{3B7C8863-D78F-101B-B9B5-04021C009402}#1.2#0"; "RICHTX32.OCX"
Object = "{831FDD16-0C5C-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCTL.OCX"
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
   Begin MSComctlLib.ProgressBar pbrStatus 
      Height          =   795
      Left            =   1620
      TabIndex        =   1
      Top             =   1200
      Width           =   1515
      _ExtentX        =   2672
      _ExtentY        =   1402
      _Version        =   393216
      Appearance      =   1
   End
   Begin InetCtlsObjects.Inet itcMain 
      Left            =   2040
      Top             =   1320
      _ExtentX        =   1005
      _ExtentY        =   1005
      _Version        =   393216
   End
   Begin RichTextLib.RichTextBox rtbHTML 
      Height          =   795
      Left            =   1620
      TabIndex        =   0
      Top             =   1200
      Width           =   1515
      _ExtentX        =   2672
      _ExtentY        =   1402
      _Version        =   393217
      Enabled         =   -1  'True
      TextRTF         =   $"frmChapter5-InternetTransfer-2.frx":0000
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

'For this example, create the following controls: _
    a RichTextBox control named rtbHTML with the _
        ScrollBars property set to rtfBoth _
    an Internet Transfer Control named itcMain _
    a ProgressBar Control named pbrStatus

Dim WithEvents cmdHTML As CommandButton
Attribute cmdHTML.VB_VarHelpID = -1

Private Sub Form_Load()
    Dim ctlVar As Control
    
    Me.Caption = "Internet Transfer Control (Asynchronous)"
    
    'Create the CommandButtons and set properties
    Set cmdHTML = Me.Controls.Add("VB.CommandButton", "cmdHTML", Me)
    cmdHTML.Caption = "Get &HTML"
    cmdHTML.TabIndex = 0
    cmdHTML.Visible = True
    
    Me.rtbHTML.TextRTF = ""
    Me.rtbHTML.TabIndex = 3
    Me.rtbHTML.Visible = True
    
    Me.pbrStatus.Height = 255
    Me.pbrStatus.Align = vbAlignBottom
    Me.pbrStatus.Min = 0
    Me.pbrStatus.Max = 7
End Sub

Private Sub Form_Resize()
    If Me.ScaleHeight < 1050 Or Me.ScaleWidth < 1050 Then
        Exit Sub
    End If
    
    cmdHTML.Move Me.ScaleWidth - 1215, Me.ScaleHeight - 750, 1095, 375
    Me.rtbHTML.Move 120, 120, Me.ScaleWidth - 240, Me.ScaleHeight - 990
End Sub

Private Sub cmdHTML_Click()
    Dim sHTML As String
    
    If Me.itcMain.StillExecuting Then
        MsgBox "A request is still processing.", vbExclamation
        Exit Sub
    End If
    
    Me.rtbHTML.Text = ""
    Me.rtbHTML.Visible = True
    Me.itcMain.Protocol = icHTTP
    Me.itcMain.RemoteHost = "www.oreilly.com/catalog/vbcnut"
    Screen.MousePointer = vbHourglass
    Me.itcMain.Execute operation:="GET"
End Sub

Private Sub itcMain_StateChanged(ByVal State As Integer)
    Dim sChunk As String
    Dim sComplete As String
    
    Select Case State
        Case icResolvingHost, icHostResolved, _
            icConnecting, icConnected, icRequesting, _
            icRequestSent
            'Because these are sequential, we’ll use them _
                for the ProgressBar
            Me.pbrStatus.Value = State
        Case icResponseCompleted
            sComplete = ""
            Do
                sChunk = Me.itcMain.GetChunk(1024, icString)
                If Len(sChunk) = 0 Then _
                    Exit Do
                sComplete = sComplete & sChunk
            Loop
            Me.rtbHTML.Text = sComplete
            Screen.MousePointer = vbDefault
        Case icError
            Me.pbrStatus.Value = 0
            MsgBox "Error " & Me.itcMain.ResponseCode & " has occurred:" & vbCrLf & Me.itcMain.ResponseInfo, vbExclamation
            Screen.MousePointer = vbDefault
        Case icDisconnected
            Me.pbrStatus.Value = 0
    End Select
End Sub

