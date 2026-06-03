VERSION 5.00
Object = "{C932BA88-4374-101B-A56C-00AA003668DC}#1.1#0"; "MSMASK32.OCX"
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
   Begin MSMask.MaskEdBox mebMain 
      Height          =   795
      Index           =   0
      Left            =   1620
      TabIndex        =   0
      Top             =   1200
      Width           =   1515
      _ExtentX        =   2672
      _ExtentY        =   1402
      _Version        =   393216
      PromptChar      =   "_"
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
'For this example, create the following controls: _
    a MaskedEditBox named mebMain with the Index _
    property set to 0 (zero)

Dim lblName As Label
Dim lblSSN As Label
Dim lblPhone As Label

Private Sub Form_Load()
    'Create/Set up controls
    Set lblName = Me.Controls.Add("vb.label", "lblName", Me)
    lblName.Caption = "&Name:"
    lblName.Visible = True
    
    Set lblSSN = Me.Controls.Add("vb.label", "lblSSN", Me)
    lblSSN.Caption = "&SSN:"
    lblSSN.Visible = True
    
    Set lblPhone = Me.Controls.Add("vb.label", "lblPhone", Me)
    lblPhone.Caption = "&Phone:"
    lblPhone.Visible = True
    
    Me.mebMain(0).Mask = ">&&&&&&&&&&&&&&&&&&&&&&&&&&&&&&"
    Me.mebMain(0).Format = ""
    
    Load Me.mebMain(1)
    Me.mebMain(1).Mask = "#########"
    Me.mebMain(1).Format = "###-##-####"
    Me.mebMain(1).Visible = True
    
    Load Me.mebMain(2)
    Me.mebMain(2).Mask = "###-###-####"
    Me.mebMain(2).Format = "(###) ###-####"
    Me.mebMain(2).Visible = True
End Sub

Private Sub Form_Resize()
    If Me.ScaleWidth < 2550 Then _
        Exit Sub
        
    lblName.Move 120, 150, 1095, 255
    Me.mebMain(0).Move 1335, 120, Me.ScaleWidth - 1455, 315
    lblSSN.Move 120, 585, 1095, 255
    Me.mebMain(1).Move 1335, 555, Me.ScaleWidth - 1455, 315
    lblPhone.Move 120, 1020, 1095, 255
    Me.mebMain(2).Move 1335, 990, Me.ScaleWidth - 1455, 315
End Sub

Private Sub mebMain_ValidationError(Index As Integer, InvalidText As String, StartPosition As Integer)
    'Beep when an incorrect character is pressed.
    Beep
End Sub
