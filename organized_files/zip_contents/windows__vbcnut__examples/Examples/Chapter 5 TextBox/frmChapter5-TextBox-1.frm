VERSION 5.00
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
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

'No Controls are needed on the form for this example

Dim WithEvents txtNumber As TextBox
Attribute txtNumber.VB_VarHelpID = -1

Private Sub Form_Load()
    'Create and/or set up Controls
    Set txtNumber = Me.Controls.Add("vb.textbox", "txtNumber", Me)
    txtNumber.Visible = True
    
    Me.Caption = "TextBox Example"
End Sub

Private Sub Form_Resize()
    If Me.ScaleWidth < 1335 Or Me.ScaleHeight < 555 Then _
        Exit Sub
    
    txtNumber.Move 120, 120, Me.ScaleWidth - 240, 315
End Sub

Private Sub txtNumber_Change()
    'Hold the last valid value
    Static vOldValue As Variant
    
    If txtNumber.Text = "" Or IsNumeric(txtNumber.Text) Then
        'When selected text is replaced, two change _
            events are fired. The first one results in the _
            selected text being gone.
        vOldValue = txtNumber.Text
    Else
        Beep
        txtNumber.Text = vOldValue
        SelectIt txtNumber
    End If
End Sub

Private Sub txtNumber_GotFocus()
    SelectIt txtNumber
End Sub

Private Sub txtNumber_KeyDown(KeyCode As Integer, Shift As Integer)
    If KeyCode = vbKeyDown Then
        'Remember, get the user out of this ASAP if we know _
            we don't want the key combo. If we checked the _
            Shift each time we would slow down the program.
        If (Shift And vbAltMask) > 0 Then
            Shell "c:\windows\calc.exe", vbNormalFocus
        End If
    End If
End Sub

Private Sub txtNumber_KeyPress(KeyAscii As Integer)
    Dim sValidChars As String
    
    sValidChars = "1234567890.,-"
    'Other characters could also be used
    
    If KeyAscii >= 32 And InStr(sValidChars, Chr(KeyAscii)) = 0 Then
        'ASCII values below 32 include backspace, ctrl-key _
            combos and others
        KeyAscii = 0
        Beep
    ElseIf KeyAscii = 13 Then
        'The user pressed Enter
        KeyAscii = 0
        SendKeys "{Tab}"
    End If
End Sub

Private Sub SelectIt(txtVar As TextBox)
    txtVar.SelStart = 0
    txtVar.SelLength = Len(txtVar.Text)
End Sub

