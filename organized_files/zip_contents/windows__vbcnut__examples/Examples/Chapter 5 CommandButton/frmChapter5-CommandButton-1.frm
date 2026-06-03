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
    Dim WithEvents lblQty As Label
Attribute lblQty.VB_VarHelpID = -1
    Dim WithEvents txtQty As TextBox
Attribute txtQty.VB_VarHelpID = -1
    Dim WithEvents cmdOK As CommandButton
Attribute cmdOK.VB_VarHelpID = -1
    Dim WithEvents cmdCancel As CommandButton
Attribute cmdCancel.VB_VarHelpID = -1

    'Only set to true when the cancel button is pressed
    Dim bmFormCancel As Boolean

Private Sub Form_Load()
    'Create and setup controls
    Set lblQty = Me.Controls.Add("vb.label", "lblQty", Me)
    lblQty.Visible = True
    lblQty.Caption = "&Quantity:"
    lblQty.TabIndex = 0
    
    Set txtQty = Me.Controls.Add("vb.textbox", "txtQty", Me)
    txtQty.Visible = True
    txtQty.Text = "0"
    txtQty.TabIndex = 1
    
    Set cmdOK = Me.Controls.Add("vb.commandbutton", "cmdOK", Me)
    cmdOK.Visible = True
    cmdOK.Caption = "Ok"
    cmdOK.Default = True
    cmdOK.TabIndex = 2
    
    Set cmdCancel = Me.Controls.Add("vb.commandbutton", "cmdCancel", Me)
    cmdCancel.Visible = True
    cmdCancel.Caption = "Cancel"
    cmdCancel.Cancel = True
    cmdCancel.TabIndex = 3
    
    'Setup screen
    Me.Caption = "Enter Quantity"
    Me.Move Me.Left, Me.Top, 3750, 1455
End Sub

Private Sub Form_Resize()
    If Me.ScaleWidth < 2550 Or Me.ScaleHeight < 1050 Then
        Exit Sub
    End If
    
    lblQty.Move 120, 180, 945, 255
    txtQty.Move 1185, 120, Me.ScaleWidth - 1305, 315
    cmdOK.Move Me.ScaleWidth - 2430, 555, 1095, 375
    cmdCancel.Move Me.ScaleWidth - 1215, 555, 1095, 375
End Sub

Private Sub cmdCancel_Click()
    'If the user uses the shortcut or escape to press _
        the Cancel button, this is set just in case _
        the LostFocus gets called.
    bmFormCancel = True
    
    'Any cleanup code here.
    Unload Me
End Sub

Private Sub cmdCancel_MouseDown(Button As Integer, Shift As Integer, X As Single, Y As Single)
    'If the user uses the mouse to press the Cancel _
        button, this is set to cancel the last control's _
        LostFocus.
    bmFormCancel = True
End Sub

Private Sub CmdOk_Click()
    'These commands force the last control's LostFocus _
        before continuing.
    cmdOK.SetFocus
    DoEvents
    
    'When validation fails in a control's LostFocus, _
        we set focus back to that control. So, if _
        this control doesn't have the focus now, we should _
        exit.
    If Me.ActiveControl <> cmdOK Then
        Exit Sub
    End If
    
    'Save data here.
    MsgBox "Data saved.", vbInformation + vbOKOnly
    
    Unload Me
End Sub

Private Sub txtQty_LostFocus()
    'If this is set to True, that means the Cancel _
        button was pressed.
    If bmFormCancel Then
        Exit Sub
    End If
    
    If Not IsNumeric(txtQty.Text) Then
        MsgBox "Quantity must be numeric", _
        vbExclamation + vbOKOnly
        txtQty.SelStart = 0
        txtQty.SelLength = Len(txtQty.Text)
        txtQty.SetFocus
    End If
End Sub

