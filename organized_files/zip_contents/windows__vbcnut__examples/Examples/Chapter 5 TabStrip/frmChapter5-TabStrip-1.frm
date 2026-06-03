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
      TabIndex        =   4
      Text            =   "Text1"
      Top             =   1380
      Width           =   1215
   End
   Begin VB.Frame fraMain 
      Caption         =   "Frame1"
      Height          =   495
      Index           =   0
      Left            =   1740
      TabIndex        =   2
      Top             =   1380
      Width           =   1215
   End
   Begin VB.CommandButton cmdMain 
      Caption         =   "Command1"
      Height          =   495
      Index           =   0
      Left            =   1740
      TabIndex        =   1
      Top             =   1380
      Width           =   1215
   End
   Begin MSComctlLib.TabStrip tbsMain 
      Height          =   795
      Left            =   1620
      TabIndex        =   0
      Top             =   1200
      Width           =   1515
      _ExtentX        =   2672
      _ExtentY        =   1402
      _Version        =   393216
      BeginProperty Tabs {1EFB6598-857C-11D1-B16A-00C0F0283628} 
         NumTabs         =   1
         BeginProperty Tab1 {1EFB659A-857C-11D1-B16A-00C0F0283628} 
            ImageVarType    =   2
         EndProperty
      EndProperty
   End
   Begin VB.Label lblMain 
      Caption         =   "Label1"
      Height          =   495
      Index           =   0
      Left            =   1740
      TabIndex        =   3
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
'For this example, create the following Controls: _
    a TabStrip named tbsMain _
    a CommandButton named cmdMain with the Index _
        property set to 0 _
    a Frame named fraMain with the Index property _
        set to 0 _
    a Label named lblMain with the Index property _
        set to 0 _
    a TextBox named txtMain with the Index property _
        set to 0

Private Sub Form_Load()
    Dim iCtr As Integer
    
    'Set up Form
    Me.Caption = "TabStrip Sample"
    
    'Set up TabStrip
    Me.tbsMain.TabIndex = 0
    Me.tbsMain.Tabs(1).Caption = "Tab &One"
    Me.tbsMain.Tabs.Add , , "Tab &Two"
    Me.tbsMain.Tabs.Add , , "Tab Thr&ee"
    
    'Set up Frame(s)
    Me.fraMain(0).BorderStyle = vbBSNone
    Load Me.fraMain(1)
    Load Me.fraMain(2)
    
    'Set up Label(s)
    For iCtr = 0 To 8
        If iCtr > 0 Then
            Load Me.lblMain(iCtr)
        End If
        
        Me.lblMain(iCtr).TabIndex = iCtr + 1
        Me.lblMain(iCtr).Caption = "Label &" & Format(iCtr, "0")
        Set Me.lblMain(iCtr).Container = Me.fraMain(Int(iCtr / 3))
        Me.lblMain(iCtr).Move 120, 180 + (315 * (iCtr Mod 3)), 1215, 255
        Me.lblMain(iCtr).Visible = True
    Next iCtr
    
    'Set up TextBox(s)
    For iCtr = 0 To 8
        If iCtr > 0 Then
            Load Me.txtMain(iCtr)
        End If
        
        Me.txtMain(iCtr).Text = ""
        Set Me.txtMain(iCtr).Container = Me.fraMain(Int(iCtr / 3))
        Me.txtMain(iCtr).Move 1335, 120 + (315 * (iCtr Mod 3)), 1215, 315
        Me.txtMain(iCtr).Visible = True
    Next iCtr
    
    'Set up CommandButton(s)
    Me.cmdMain(0).Caption = "Cancel"
    Me.cmdMain(0).Cancel = True
    Load Me.cmdMain(1)
    Me.cmdMain(1).Caption = "Ok"
    Me.cmdMain(1).Default = True
    Me.cmdMain(1).Visible = True
End Sub

Private Sub Form_Resize()
    Dim ctlVar As Control
    
    'We want the TabStrip to occupy the entire form _
        except for some space at the bottom for the _
        buttons. As always, we'll put a 120 twip _
        border around and between all controls.
    Me.tbsMain.Move 120, 120, Me.ScaleWidth - 240, Me.ScaleHeight - 735
    For Each ctlVar In Me.fraMain
        ctlVar.Move Me.tbsMain.ClientLeft, Me.tbsMain.ClientTop, Me.tbsMain.ClientWidth, Me.tbsMain.ClientHeight
    Next ctlVar
    
    For Each ctlVar In Me.cmdMain
        ctlVar.Move Me.ScaleWidth - (1215 * (ctlVar.Index + 1)), Me.ScaleHeight - 495, 1095, 375
    Next ctlVar
End Sub

Private Sub tbsMain_Click()
    Dim ctlVar As Control
    
    For Each ctlVar In Me.fraMain
        If ctlVar.Index = Me.tbsMain.SelectedItem.Index - 1 Then
            'Show the corresponding frame and send _
                it to the front
            ctlVar.Visible = True
            ctlVar.ZOrder 0
        Else
            'Hide the corresponding Frame
            ctlVar.Visible = False
        End If
    Next ctlVar
End Sub

Private Sub cmdMain_Click(Index As Integer)
    'Normally we'd take some sort of action here, but _
        that would have little to do with the TabStrip
    Unload Me
End Sub
