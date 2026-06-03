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
   Begin VB.TextBox txtMain 
      Height          =   495
      Index           =   0
      Left            =   1740
      TabIndex        =   1
      Text            =   "Text1"
      Top             =   1380
      Width           =   1215
   End
   Begin MSComctlLib.StatusBar sbrMain 
      Align           =   2  'Align Bottom
      Height          =   375
      Left            =   0
      TabIndex        =   0
      Top             =   2820
      Width           =   4680
      _ExtentX        =   8255
      _ExtentY        =   661
      _Version        =   393216
      BeginProperty Panels {8E3867A5-8586-11D1-B16A-00C0F0283628} 
         NumPanels       =   1
         BeginProperty Panel1 {8E3867AB-8586-11D1-B16A-00C0F0283628} 
         EndProperty
      EndProperty
   End
   Begin VB.Label lblMain 
      Caption         =   "Label1"
      Height          =   495
      Index           =   0
      Left            =   1740
      TabIndex        =   2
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
'For this exampe, create the following controls: _
    a StatusBar named sbrMain _
    a TextBox named txtMain with the Index property _
        set to 0 _
    a Label named lblMain with the Index [roperty _
        set to 0

Private Sub Form_Load()
Dim iCtr As Integer
Dim pnlAdd As Panel
'Create and/or set up Controls
For iCtr = 0 To 9
If iCtr > 0 Then
Load Me.lblMain(iCtr)
Load Me.txtMain(iCtr)
End If
Me.lblMain(iCtr).Visible = True
Me.lblMain(iCtr).Caption = "Field " & _
Format$(iCtr + 1, "0")
Me.lblMain(iCtr).TabIndex = iCtr * 2
Me.txtMain(iCtr).Visible = True
Me.txtMain(iCtr).Text = ""
Me.txtMain(iCtr).TabIndex = iCtr * 2 + 1
Next iCtr
'Create Panels and Set Panel Properties
sbrMain.Panels(1).AutoSize = sbrSpring
Set pnlAdd = sbrMain.Panels.Add(Index:=2, _
Style:=sbrCaps)
pnlAdd.Alignment = sbrCenter
pnlAdd.AutoSize = sbrContents
pnlAdd.Width = 1
Set pnlAdd = sbrMain.Panels.Add(Index:=3, _
Style:=sbrNum)
pnlAdd.Alignment = sbrCenter
pnlAdd.AutoSize = sbrContents
pnlAdd.Width = 1
Set pnlAdd = sbrMain.Panels.Add(Index:=4, _
Style:=sbrIns)
pnlAdd.Alignment = sbrCenter
pnlAdd.AutoSize = sbrContents
pnlAdd.Width = 1
Set pnlAdd = sbrMain.Panels.Add(Index:=5, _
Style:=sbrScrl)
pnlAdd.Alignment = sbrCenter
pnlAdd.AutoSize = sbrContents
pnlAdd.Width = 1
Set pnlAdd = sbrMain.Panels.Add(Index:=6, _
Style:=sbrDate)
pnlAdd.Alignment = sbrCenter
pnlAdd.AutoSize = sbrContents
pnlAdd.Bevel = sbrNoBevel
pnlAdd.Width = 1
Set pnlAdd = sbrMain.Panels.Add(Index:=7, _
Style:=sbrTime)
pnlAdd.Alignment = sbrCenter
pnlAdd.AutoSize = sbrContents
pnlAdd.Bevel = sbrNoBevel
pnlAdd.Width = 1
Me.Caption = "StatusBar"
Me.Move Me.Left, Me.Top, 6500, 5250
End Sub
Private Sub Form_Resize()
Dim iCtr As Integer
If Me.ScaleHeight < 500 Or Me.ScaleWidth < 2550 Then _
Exit Sub
For iCtr = 0 To 9
Me.lblMain(iCtr).Move _
120, (120 * iCtr) + (315 * iCtr) + 180, 1095, 255
Me.txtMain(iCtr).Move _
1335, (120 * iCtr) + (315 * iCtr) + 120, _
Me.ScaleWidth - 1455, 315
Next iCtr
End Sub
Private Sub txtMain_GotFocus(Index As Integer)
'Update the contents of Panel 1 based on the current TextBox
sbrMain.Panels(1).Text = _
"Enter value for " & lblMain(Index).Caption
End Sub


