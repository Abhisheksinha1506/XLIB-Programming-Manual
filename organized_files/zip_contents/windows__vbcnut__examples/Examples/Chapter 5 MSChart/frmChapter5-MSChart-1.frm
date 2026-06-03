VERSION 5.00
Object = "{65E121D4-0C60-11D2-A9FC-0000F8754DA1}#2.0#0"; "MSCHRT20.OCX"
Begin VB.Form Form1 
   Caption         =   "Form1"
   ClientHeight    =   3195
   ClientLeft      =   165
   ClientTop       =   735
   ClientWidth     =   4680
   LinkTopic       =   "Form1"
   ScaleHeight     =   3195
   ScaleWidth      =   4680
   StartUpPosition =   3  'Windows Default
   Begin MSChart20Lib.MSChart chtMain 
      Height          =   795
      Left            =   1620
      OleObjectBlob   =   "frmChapter5-MSChart-1.frx":0000
      TabIndex        =   0
      Top             =   1200
      Width           =   1515
   End
   Begin VB.Menu mnuPopupTop 
      Caption         =   ""
      Begin VB.Menu mnuPopup 
         Caption         =   ""
         Index           =   0
      End
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
'For this example, create the following controls: _
    an MSChart control named chtMain _
    a Menu named mnuPopupTop with a child menu called _
        mnuPopup with the Index property set to 0 (Zero)

Dim WithEvents cmdMain1 As CommandButton
Attribute cmdMain1.VB_VarHelpID = -1
Dim WithEvents cmdMain2 As CommandButton
Attribute cmdMain2.VB_VarHelpID = -1
Dim WithEvents cmdMain3 As CommandButton
Attribute cmdMain3.VB_VarHelpID = -1
Dim WithEvents cmdReset As CommandButton
Attribute cmdReset.VB_VarHelpID = -1
Dim WithEvents optColumns As OptionButton
Attribute optColumns.VB_VarHelpID = -1
Dim WithEvents optRows As OptionButton
Attribute optRows.VB_VarHelpID = -1

Private Sub Form_Activate()
    UpdateChart
End Sub

Private Sub Form_Load()
    Dim iCtr As Integer
    
    'Create/Set up controls
    Set cmdMain1 = Me.Controls.Add("vb.commandbutton", "cmdMain1", Me)
    cmdMain1.Visible = True
    cmdMain1.Caption = "&1"
    
    Set cmdMain2 = Me.Controls.Add("vb.commandbutton", "cmdMain2", Me)
    cmdMain2.Visible = True
    cmdMain2.Caption = "&2"
    
    Set cmdMain3 = Me.Controls.Add("vb.commandbutton", "cmdMain3", Me)
    cmdMain3.Visible = True
    cmdMain3.Caption = "&3"
    
    Set cmdReset = Me.Controls.Add("vb.commandbutton", "cmdReset", Me)
    cmdReset.Visible = True
    cmdReset.Caption = "&Reset"
    
    Set optColumns = Me.Controls.Add("vb.optionbutton", "optColumns", Me)
    optColumns.Visible = True
    optColumns.Caption = "Values in &Columns"
    optColumns.Value = True
    
    Set optRows = Me.Controls.Add("vb.optionbutton", "optRows", Me)
    optRows.Visible = True
    optRows.Caption = "Values in Ro&ws"
    
    Me.mnuPopupTop.Visible = False
    Me.mnuPopupTop.Caption = "&Chart Types"
    Me.mnuPopup(0).Caption = "3D"
    
    Load Me.mnuPopup(1)
    Me.mnuPopup(1).Caption = "-"
    
    Load Me.mnuPopup(2)
    Me.mnuPopup(2).Caption = "Pie"
    
    Load Me.mnuPopup(3)
    Me.mnuPopup(3).Caption = "Area"
    
    Load Me.mnuPopup(4)
    Me.mnuPopup(4).Caption = "Bar"
    Me.mnuPopup(4).Checked = True
    
    Load Me.mnuPopup(5)
    Me.mnuPopup(5).Caption = "Line"
    Me.mnuPopupTop.Visible = True
    
    cmdReset.Value = True
End Sub

Private Sub Form_Resize()
    If Me.ScaleHeight < 3140 Or Me.ScaleWidth < 2550 Then
        Exit Sub
    End If
    
    cmdMain1.Move 120, 120, 1095, 375
    cmdMain2.Move 120, 605, 1095, 375
    cmdMain3.Move 120, 1120, 1095, 375
    cmdReset.Move 120, 1635, 1095, 375
    optColumns.Move 120, 2150, 1095, 495
    optRows.Move 120, 2645, 1095, 495
    Me.chtMain.Move 1335, 120, Me.ScaleWidth - 1455, Me.ScaleHeight - 240
End Sub

Private Sub chtMain_MouseDown(Button As Integer, Shift As Integer, X As Single, Y As Single)
    If (Button And vbRightButton) > 0 Then _
        PopupMenu Me.mnuPopupTop
End Sub

Private Sub cmdMain1_Click()
    cmdMain1.Tag = cmdMain1.Tag + 1
    UpdateChart
End Sub

Private Sub cmdMain2_Click()
    cmdMain2.Tag = cmdMain2.Tag + 1
    UpdateChart
End Sub

Private Sub cmdMain3_Click()
    cmdMain3.Tag = cmdMain3.Tag + 1
    UpdateChart
End Sub

Private Sub cmdReset_Click()
    cmdMain1.Tag = 0
    cmdMain2.Tag = 0
    cmdMain3.Tag = 0
    
    UpdateChart
End Sub

Private Sub mnuPopup_Click(Index As Integer)
    Dim iCtr As Integer
    
    'Update the menu
    Select Case Index
        Case 0 '3D
            If Me.mnuPopup(0).Checked Then
                Me.mnuPopup(0).Checked = False
            Else
                Me.mnuPopup(0).Checked = True
            End If
        Case 1 'Separator - no effect
        Case Else
            For iCtr = 2 To 5
                If iCtr = Index Then
                    Me.mnuPopup(iCtr).Checked = True
                Else
                    Me.mnuPopup(iCtr).Checked = False
                End If
            Next iCtr
    End Select
    
    UpdateChart
End Sub

Private Sub optColumns_Click()
    UpdateChart
End Sub

Private Sub optRows_Click()
    UpdateChart
End Sub

Private Sub UpdateChart()
    If Not Me.Visible Then _
        Exit Sub
    
    If optColumns Then
        Me.chtMain.RowCount = 1
        Me.chtMain.Row = 1
        Me.chtMain.ColumnCount = 3
        Me.chtMain.Column = 1
        Me.chtMain.Data = cmdMain1.Tag
        Me.chtMain.Column = 2
        Me.chtMain.Data = cmdMain2.Tag
        Me.chtMain.Column = 3
        Me.chtMain.Data = cmdMain3.Tag
    Else
        Me.chtMain.ColumnCount = 1
        Me.chtMain.Column = 1
        Me.chtMain.RowCount = 3
        Me.chtMain.Row = 1
        Me.chtMain.Data = cmdMain1.Tag
        Me.chtMain.Row = 2
        Me.chtMain.Data = cmdMain2.Tag
        Me.chtMain.Row = 3
        Me.chtMain.Data = cmdMain3.Tag
    End If
    Select Case True
        Case Me.mnuPopup(2).Checked
            Me.chtMain.chartType = VtChChartType2dPie
        Case Me.mnuPopup(3).Checked
            If Me.mnuPopup(0).Checked Then
                Me.chtMain.chartType = VtChChartType3dArea
            Else
                Me.chtMain.chartType = VtChChartType2dArea
            End If
        Case Me.mnuPopup(4).Checked
            If Me.mnuPopup(0).Checked Then
                Me.chtMain.chartType = VtChChartType3dBar
            Else
                Me.chtMain.chartType = VtChChartType2dBar
            End If
        Case Me.mnuPopup(5).Checked
            If Me.mnuPopup(0).Checked Then
                Me.chtMain.chartType = VtChChartType3dLine
            Else
                Me.chtMain.chartType = VtChChartType2dLine
            End If
    End Select
End Sub

