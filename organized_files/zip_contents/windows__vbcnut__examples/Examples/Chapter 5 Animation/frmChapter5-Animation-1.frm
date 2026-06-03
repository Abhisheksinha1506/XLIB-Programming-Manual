VERSION 5.00
Object = "{86CF1D34-0C5F-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCOMCT2.OCX"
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
   Begin MSComCtl2.Animation aniMain 
      Height          =   555
      Left            =   1800
      TabIndex        =   0
      Top             =   1320
      Width           =   1155
      _ExtentX        =   2037
      _ExtentY        =   979
      _Version        =   393216
      Center          =   -1  'True
      FullWidth       =   77
      FullHeight      =   37
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
'For this example, create the following controls: _
    an Animation control named aniMain with the Center _
    property set to True and the BackStyle property _
    set to 0 - cc2BackstyleTransparent

Private Sub Form_Load()
    'I used the FILENUKE.AVI file which comes with VB
    Me.aniMain.Open "FILENUKE.AVI"
    'Note: If the above AVI file is in the applicaton directory, the following line will work:
    'Me.aniMain.Open App.Path & "\FILENUKE.AVI"
End Sub

Private Sub Form_Resize()
    If Me.ScaleHeight < 555 Or Me.ScaleWidth < 1095 Then _
        Exit Sub
    
    Me.aniMain.Move 120, 120, Me.ScaleWidth - 240, _
    Me.ScaleHeight - 240
End Sub

Private Sub Form_Activate()
    Me.aniMain.Play
End Sub

