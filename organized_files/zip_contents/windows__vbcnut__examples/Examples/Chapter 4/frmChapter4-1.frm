VERSION 5.00
Begin VB.Form frmChild 
   Caption         =   "Form1"
   ClientHeight    =   3195
   ClientLeft      =   60
   ClientTop       =   345
   ClientWidth     =   4680
   LinkTopic       =   "Form1"
   MDIChild        =   -1  'True
   ScaleHeight     =   3195
   ScaleWidth      =   4680
   Begin VB.TextBox txtMain 
      Height          =   495
      Left            =   1740
      MultiLine       =   -1  'True
      TabIndex        =   0
      Text            =   "frmChapter4-1.frx":0000
      Top             =   1380
      Width           =   1215
   End
End
Attribute VB_Name = "frmChild"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
'This Form should have its Name property set to _
        frmChild and its MDIChild property set to True. _
    It should also contain a TextBox named txtMain _
    with its MultiLine property set to True

Private Sub Form_Load()
    Me.txtMain.Text = ""
End Sub

Private Sub Form_Resize()
    If Me.ScaleWidth < 1335 Or Me.ScaleHeight < 555 Then
        Exit Sub
    End If

    Me.txtMain.Move 120, 120, _
    Me.ScaleWidth - 240, Me.ScaleHeight - 240
End Sub
