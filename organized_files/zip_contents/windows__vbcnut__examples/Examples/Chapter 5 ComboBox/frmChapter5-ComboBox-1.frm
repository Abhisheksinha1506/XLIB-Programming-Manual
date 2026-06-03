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
   Begin VB.ComboBox cboMain 
      Height          =   315
      Left            =   1560
      TabIndex        =   0
      Text            =   "Combo1"
      Top             =   1260
      Width           =   1215
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
'For this example, create a ComboBox named cboMain

Private txtMain As TextBox

Private Sub Form_Load()
    Set txtMain = Me.Controls.Add("vb.textbox", "txtMain", Me)
    txtMain.Text = ""
    txtMain.Visible = True
End Sub

Private Sub cboMain_LostFocus()
    Dim bFound As Boolean
    Dim iCtr As Integer
    
    If cboMain.ListIndex = -1 Then
        'Item is not on the list
        If IsEmpty(cboMain.Text) Then
            'Nothing entered
            Exit Sub
        End If
        For iCtr = 1 To cboMain.ListCount - 1
            'See if entered item is in the list
            If StrComp(Trim(cboMain.List(iCtr)), Trim(cboMain.Text), vbTextCompare) = 0 Then
                'Disregard case
                bFound = True
                'It is in the list
                Exit For
            End If
        Next iCtr
        If bFound Then
            cboMain.ListIndex = iCtr
            'Go to entered item
        Else
            cboMain.AddItem cboMain.Text
            'Add entered item
            cboMain.ListIndex = cboMain.NewIndex
            'Go to new item
        End If
    End If
End Sub

'The following is not in the book
Private Sub Form_Activate()
    Static bRunOnce As Boolean
    
    If Not bRunOnce Then
        MsgBox "Enter a value into the ComboBox and then select the TextBox. The value should be added to the dropdown list."
        bRunOnce = True
    End If
End Sub



