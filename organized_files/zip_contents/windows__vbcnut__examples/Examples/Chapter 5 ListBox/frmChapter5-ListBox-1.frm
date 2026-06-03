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
   Begin VB.ListBox lstNumbers 
      Height          =   450
      Left            =   1740
      MultiSelect     =   1  'Simple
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
    a ListBox called lstNumbers with the MultiSelect _
    property set to 1 - Simple

Dim chkEven As CheckBox
Dim chkOdd As CheckBox

Private Sub Form_Load()
    'Create and/or set up Controls
    Me.Caption = "CheckBox Example"
    Me.lstNumbers.TabIndex = 0
    Me.lstNumbers.AddItem 1
    Me.lstNumbers.AddItem 2
    Me.lstNumbers.AddItem 3
    Me.lstNumbers.AddItem 4
    Me.lstNumbers.AddItem 5
    Me.lstNumbers.AddItem 6
    Me.lstNumbers.AddItem 7
    Me.lstNumbers.AddItem 8
    Me.lstNumbers.AddItem 9
    Me.lstNumbers.AddItem 10
    
    Set chkEven = Me.Controls.Add("vb.checkbox", "chkEven", Me)
    chkEven.Visible = True
    chkEven.Caption = "Even Numbers Selected"
    
    Set chkOdd = Me.Controls.Add("vb.checkbox", "chkOdd", Me)
    chkOdd.Visible = True
    chkOdd.Caption = "Odd Numbers Selected"
End Sub

Private Sub Form_Resize()
    If Me.ScaleHeight < 1425 Or Me.ScaleWidth < 1335 Then _
        Exit Sub
    
    Me.lstNumbers.Move 120, 120, Me.ScaleWidth - 240, Me.ScaleHeight - 1110
    chkEven.Move 120, Me.ScaleHeight - 870, Me.ScaleWidth - 240, 315
    chkOdd.Move 120, Me.ScaleHeight - 435, Me.ScaleWidth - 240, 315
End Sub

Private Sub lstNumbers_Click()
    'This will fire everytime the selection changes
    UpdateCheckBoxes
End Sub

Private Sub UpdateCheckBoxes()
    Dim iCtr As Integer
    Dim iEven As Integer
    Dim iOdd As Integer
    
    'First, we'll get a count of odd and even numbers selected
    For iCtr = 0 To Me.lstNumbers.ListCount - 1
        If Me.lstNumbers.Selected(iCtr) Then
            If Val(Me.lstNumbers.List(iCtr)) Mod 2 = 0 Then
                iEven = iEven + 1
            Else
                iOdd = iOdd + 1
            End If
        End If
    Next iCtr
    
    'Then we'll update the state of the CheckBoxes based on those counts
    If iEven = 0 Then
        If iOdd = 0 Then
            chkEven.Value = vbUnchecked
            chkOdd.Value = vbUnchecked
        Else
            chkEven.Value = vbUnchecked
            chkOdd.Value = vbChecked
        End If
    Else
        If iOdd = 0 Then
            chkEven.Value = vbChecked
            chkOdd.Value = vbUnchecked
        Else
            chkEven.Value = vbGrayed
            chkOdd.Value = vbGrayed
        End If
    End If
End Sub
