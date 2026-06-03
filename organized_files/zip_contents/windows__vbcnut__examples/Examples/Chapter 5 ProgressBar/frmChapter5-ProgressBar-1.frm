VERSION 5.00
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
   Begin MSComctlLib.ProgressBar pbrUpdate 
      Height          =   795
      Left            =   1620
      TabIndex        =   0
      Top             =   1200
      Width           =   1515
      _ExtentX        =   2672
      _ExtentY        =   1402
      _Version        =   393216
      Appearance      =   1
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
'For this example, create the following controls: _
    a ProgressBar named pbrUpdate

Dim lblUpdate As Label
Dim txtFont As TextBox

Dim WithEvents cmdUpdate As CommandButton
Attribute cmdUpdate.VB_VarHelpID = -1

'Set up an enumeration to track the status
Private Enum UPD_STAT
    updBefore
    updDuring
    updAfter
    updAbort
End Enum

Private miStatus As UPD_STAT
'Variable to track status - will be maintainted _
    through a property

Private Property Get UpdateStatus() As UPD_STAT
    UpdateStatus = miStatus
End Property

Private Property Let UpdateStatus(iStatus As UPD_STAT)
    miStatus = iStatus
End Property

Private Sub Form_Load()
    'Create and/or set up controls
    Set lblUpdate = Me.Controls.Add("vb.label", "lblUpdate", Me)
    lblUpdate.Visible = True
    lblUpdate.Caption = ""
    lblUpdate.Alignment = 2 'Center
    
    Set txtFont = Me.Controls.Add("vb.textbox", "txtFont", Me)
    txtFont.Visible = True
    txtFont.Text = "Font Sample"
    
    Set cmdUpdate = Me.Controls.Add("vb.commandbutton", "cmdUpdate", Me)
    cmdUpdate.Visible = True
    cmdUpdate.Caption = "Start"
    
    Me.Caption = "ProgressBar"
    Me.Move Me.Left, Me.Top, 4800, 1700
    
    UpdateStatus = updBefore
End Sub

Private Sub Form_Resize()
    If Me.ScaleHeight < 1290 Or Me.ScaleWidth < 2550 Then _
        Exit Sub
    
    lblUpdate.Move 120, 120, Me.ScaleWidth - 240, 255
    pbrUpdate.Move 120, 375, Me.ScaleWidth - 240, 315
    txtFont.Move 120, Me.ScaleHeight - 435, Me.ScaleWidth - 1455, 315
    cmdUpdate.Move Me.ScaleWidth - 1215, Me.ScaleHeight - 495, 1095, 375
End Sub

Private Sub cmdUpdate_Click()
    'Based on the current status, the command button can _
        do different things.
    Select Case UpdateStatus
        Case updBefore
            DoUpdate
        Case updDuring
            If MsgBox("Stop Processing?", vbQuestion + vbYesNo) = vbYes Then _
                UpdateStatus = updAbort
        Case updAfter
            Unload Me
    End Select
End Sub

Private Sub DoUpdate()
    Dim iCtr As Integer
    
    UpdateStatus = updDuring
    pbrUpdate.Min = 0
    pbrUpdate.Max = Screen.FontCount
    cmdUpdate.Caption = "&Abort"
    
    For iCtr = 0 To Screen.FontCount - 1
        If UpdateStatus = updAbort Then _
            Exit For
        txtFont.Font = Screen.Fonts(iCtr)
        txtFont.FontBold = False
        txtFont.FontItalic = False
        lblUpdate.Caption = "Displaying " & iCtr & " of " & Screen.FontCount
        pbrUpdate.Value = iCtr
        DoEvents
    Next iCtr
    
    If UpdateStatus = updAbort Then
        lblUpdate.Caption = "Aborted"
    Else
        lblUpdate.Caption = "Finished"
    End If
    
    pbrUpdate.Value = 0
    UpdateStatus = updAfter
    cmdUpdate.Caption = "&Exit"
End Sub
