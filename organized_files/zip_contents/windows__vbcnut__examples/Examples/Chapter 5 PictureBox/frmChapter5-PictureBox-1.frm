VERSION 5.00
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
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
   Begin MSComDlg.CommonDialog cdlForeColor 
      Left            =   2100
      Top             =   1380
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin MSComDlg.CommonDialog cdlFillColor 
      Left            =   2100
      Top             =   1380
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin VB.ComboBox cboValues 
      Height          =   315
      Index           =   0
      Left            =   1740
      Style           =   2  'Dropdown List
      TabIndex        =   0
      Top             =   1440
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
    a ComboBox named cboValues with the Index property _
        set to 0 and the Style set to 2 - Dropdown List _
    2 CommonDialog controls named cdlFillColor and _
        cdlForeColor _
    You'll also need an image file named TEST.BMP in the _
        current directory (or alter the LoadPicture statement)

Private lFillColor As Long
Private WithEvents picMain As PictureBox
Attribute picMain.VB_VarHelpID = -1
Private WithEvents lblDrawMode As Label
Attribute lblDrawMode.VB_VarHelpID = -1
Private WithEvents lblDrawStyle As Label
Attribute lblDrawStyle.VB_VarHelpID = -1
Private WithEvents lblDrawWidth As Label
Attribute lblDrawWidth.VB_VarHelpID = -1
Private WithEvents lblFillStyle As Label
Attribute lblFillStyle.VB_VarHelpID = -1
Private WithEvents txtWidth As TextBox
Attribute txtWidth.VB_VarHelpID = -1
Private WithEvents cmdFillColor As CommandButton
Attribute cmdFillColor.VB_VarHelpID = -1
Private WithEvents cmdForeColor As CommandButton
Attribute cmdForeColor.VB_VarHelpID = -1
Private WithEvents cmdDraw As CommandButton
Attribute cmdDraw.VB_VarHelpID = -1
Private WithEvents cmdReset As CommandButton
Attribute cmdReset.VB_VarHelpID = -1

Private Sub cmdFillColor_Click()
    'We'll just use the CommonDialog's Color property _
        when we need it, so there's no reason to store it _
        to a variable
    Me.cdlFillColor.ShowColor
End Sub

Private Sub cmdForeColor_Click()
    'We'll just use the CommonDialog's Color property _
        when we need it, so there's no reason to store _
        it to a variable
    Me.cdlForeColor.ShowColor
End Sub

Private Sub cmdDraw_Click()
    'Set all properties according to the user's _
        selections
    picMain.DrawMode = Me.cboValues(0).ItemData(Me.cboValues(0).ListIndex)
    picMain.DrawStyle = Me.cboValues(1).ItemData(Me.cboValues(1).ListIndex)
    picMain.DrawWidth = txtWidth.Text
    picMain.FillColor = Me.cdlFillColor.Color
    picMain.FillStyle = Me.cboValues(2).ItemData(Me.cboValues(2).ListIndex)
    picMain.ForeColor = Me.cdlForeColor.Color
    'Upper-left corner, draw a circle. We need to make _
        sure the circle will fit into the quadrant, so we _
        compare the width to the height in the IIF function
    picMain.Circle (picMain.ScaleWidth / 4, picMain.ScaleHeight / 4), IIf(picMain.ScaleHeight > picMain.ScaleWidth, picMain.ScaleWidth / 4, picMain.ScaleHeight / 4)
    'Upper-right corner, draw a horizontal line and a _
        vertical line
    picMain.Line (picMain.ScaleWidth / 2, picMain.ScaleHeight / 4)-(picMain.ScaleWidth, picMain.ScaleHeight / 4)
    picMain.Line (picMain.ScaleWidth / 2 + picMain.ScaleWidth / 4, 0)-(picMain.ScaleWidth / 2 + picMain.ScaleWidth / 4, Me.ScaleHeight / 2)
    'Upper-left corner, draw a box (B parameter set)
    picMain.Line (0, picMain.ScaleHeight / 2)-(picMain.ScaleWidth / 2, picMain.ScaleHeight), , B
    'Upper-left corner, draw a box (BF parameter set)
    picMain.Line (picMain.ScaleWidth / 2, picMain.ScaleHeight / 2)-(picMain.ScaleWidth, picMain.ScaleHeight), , BF
    'This messagebox is just a reminder. Feel free to _
        comment this line out. I did :)
    MsgBox "Upper Left - Circle" & vbCrLf & "Upper Right – Horizontal Line and " & "Vertical Line" & vbCrLf & "Lower Left - Box with 'B' only" & vbCrLf & "Lower Right - Box with 'BF'"
End Sub

Private Sub cmdReset_Click()
    'This gets rid of all the drawing we've done
    picMain.Cls
End Sub

Private Sub Form_Load()
    Dim lCtr As Long
    
    'Create more ComboBox controls and set properties
    For lCtr = 0 To 2
        If lCtr > 0 Then _
            Load Me.cboValues(lCtr)
        
        Me.cboValues(lCtr).TabIndex = lCtr
        Me.cboValues(lCtr).Visible = True
    Next lCtr
    
    'Create all other controls and set properties
    Set picMain = Me.Controls.Add("vb.picturebox", "picMain", Me)
    picMain.Visible = True
    
    'Change this next line if necessary to a valid image
    picMain.Picture = LoadPicture("TEST.BMP")
    Set lblDrawMode = Me.Controls.Add("vb.label", "lblDrawMode", Me)
    lblDrawMode.TabIndex = 0
    lblDrawMode.Visible = True
    lblDrawMode.Caption = "DrawMode:"
    
    Set lblDrawStyle = Me.Controls.Add("vb.label", "lblDrawStyle", Me)
    lblDrawStyle.TabIndex = 2
    lblDrawStyle.Visible = True
    lblDrawStyle.Caption = "DrawStyle:"
    
    Set lblDrawWidth = Me.Controls.Add("vb.label", "lblDrawWidth", Me)
    lblDrawWidth.TabIndex = 4
    lblDrawWidth.Visible = True
    lblDrawWidth.Caption = "DrawWidth:"
    
    Set txtWidth = Me.Controls.Add("vb.textbox", "txtWidth", Me)
    txtWidth.TabIndex = 5
    txtWidth.Visible = True
    txtWidth.Text = 1
    
    Set cmdFillColor = Me.Controls.Add("vb.commandbutton", "cmdFillColor", Me)
    cmdFillColor.TabIndex = 6
    cmdFillColor.Visible = True
    cmdFillColor.Caption = "FillColor"
    
    Set lblFillStyle = Me.Controls.Add("vb.label", "lblFillStyle", Me)
    lblFillStyle.TabIndex = 7
    lblFillStyle.Visible = True
    lblFillStyle.Caption = "FillStyle:"
    
    Set cmdForeColor = Me.Controls.Add("vb.commandbutton", "cmdForeColor", Me)
    cmdForeColor.TabIndex = 9
    cmdForeColor.Visible = True
    cmdForeColor.Caption = "ForeColor"
    
    Set cmdDraw = Me.Controls.Add("vb.commandbutton", "cmdDraw", Me)
    cmdDraw.TabIndex = 10
    cmdDraw.Visible = True
    cmdDraw.Caption = "Draw"
    
    Set cmdReset = Me.Controls.Add("vb.commandbutton", "cmdReset", Me)
    cmdReset.TabIndex = 11
    cmdReset.Visible = True
    cmdReset.Caption = "Reset"
    
    'Set up the CommonDialog controls so they remember _
        the color last used and initialize to black
    Me.cdlFillColor.Flags = cdlCCRGBInit
    Me.cdlFillColor.Color = vbBlack
    Me.cdlForeColor.Flags = cdlCCRGBInit
    Me.cdlForeColor.Color = vbBlack
    
    LoadCombos
    
    Me.Caption = "PictureBox Example"
    
    Me.Height = 5235
    Me.Width = 7530
End Sub

Private Sub Form_Resize()
    'Without going into too much detail, this arranges _
        the form for the picturebox taking the upper-left _
        and doing all the resizing, the user entry _
        controls down the right side, and the commands _
        centered at the bottom
    If Me.Width < 3645 Or Me.Height < 5235 Then _
        Exit Sub
        
    picMain.Move 120, 120, Me.ScaleWidth - 2550, Me.ScaleHeight - 735
    lblDrawMode.Move Me.ScaleWidth - 2310, 180, 2190, 255
    Me.cboValues(0).Move Me.ScaleWidth - 2310, 495, 2190
    lblDrawStyle.Move Me.ScaleWidth - 2310, 990, 2190, 255
    Me.cboValues(1).Move Me.ScaleWidth - 2310, 1305, 2190
    lblDrawWidth.Move Me.ScaleWidth - 2310, 1740, 2190, 255
    txtWidth.Move Me.ScaleWidth - 2310, 2115, 2190, 315
    cmdFillColor.Move Me.ScaleWidth - 2310, 2550, 2190, 375
    lblFillStyle.Move Me.ScaleWidth - 2310, 3045, 2190, 255
    Me.cboValues(2).Move Me.ScaleWidth - 2310, 3420, 2190
    cmdForeColor.Move Me.ScaleWidth - 2310, 3855, 2190, 375
    cmdDraw.Move Me.ScaleWidth / 2 - 1155, Me.ScaleHeight - 495, 1095, 375
    cmdReset.Move Me.ScaleWidth / 2 + 60, Me.ScaleHeight - 495, 1095, 375
End Sub

Private Sub LoadCombos()
    'Load the DrawMode values into cblValues(0)
    Me.cboValues(0).AddItem "1 - vbBlackness"
    Me.cboValues(0).ItemData(Me.cboValues(0).NewIndex) = 1
    Me.cboValues(0).AddItem "2 - vbNotMergePen"
    Me.cboValues(0).ItemData(Me.cboValues(0).NewIndex) = 2
    Me.cboValues(0).AddItem "3 - vbMaskNotPen"
    Me.cboValues(0).ItemData(Me.cboValues(0).NewIndex) = 3
    Me.cboValues(0).AddItem "4 - vbNotCopyPen"
    Me.cboValues(0).ItemData(Me.cboValues(0).NewIndex) = 4
    Me.cboValues(0).AddItem "5 - vbMaskPenNot"
    Me.cboValues(0).ItemData(Me.cboValues(0).NewIndex) = 5
    Me.cboValues(0).AddItem "6 - vbInvert"
    Me.cboValues(0).ItemData(Me.cboValues(0).NewIndex) = 6
    Me.cboValues(0).AddItem "7 - vbXorPen"
    Me.cboValues(0).ItemData(Me.cboValues(0).NewIndex) = 7
    Me.cboValues(0).AddItem "8 - vbNotMaskPen"
    Me.cboValues(0).ItemData(Me.cboValues(0).NewIndex) = 8
    Me.cboValues(0).AddItem "9 - vbMaskPen"
    Me.cboValues(0).ItemData(Me.cboValues(0).NewIndex) = 9
    Me.cboValues(0).AddItem "10 - vbNotXorPen"
    Me.cboValues(0).ItemData(Me.cboValues(0).NewIndex) = 10
    Me.cboValues(0).AddItem "11 - vbNop"
    Me.cboValues(0).ItemData(Me.cboValues(0).NewIndex) = 11
    Me.cboValues(0).AddItem "12 - vbMergeNotPen"
    Me.cboValues(0).ItemData(Me.cboValues(0).NewIndex) = 12
    Me.cboValues(0).AddItem "13 - vbCopyPen"
    Me.cboValues(0).ItemData(Me.cboValues(0).NewIndex) = 13
    Me.cboValues(0).AddItem "14 - vbMergePenNot"
    Me.cboValues(0).ItemData(Me.cboValues(0).NewIndex) = 14
    Me.cboValues(0).AddItem "15 - vbMergePen"
    Me.cboValues(0).ItemData(Me.cboValues(0).NewIndex) = 15
    Me.cboValues(0).AddItem "16 - vbWhiteness"
    Me.cboValues(0).ItemData(Me.cboValues(0).NewIndex) = 16
    
    'Load the DrawStyle values into cblValues(1)
    Me.cboValues(1).AddItem "0 - vbSolid"
    Me.cboValues(1).ItemData(Me.cboValues(1).NewIndex) = 0
    Me.cboValues(1).AddItem "1 - vbDash"
    Me.cboValues(1).ItemData(Me.cboValues(1).NewIndex) = 1
    Me.cboValues(1).AddItem "2 - vbDot"
    Me.cboValues(1).ItemData(Me.cboValues(1).NewIndex) = 2
    Me.cboValues(1).AddItem "3 - vbDashDot"
    Me.cboValues(1).ItemData(Me.cboValues(1).NewIndex) = 3
    Me.cboValues(1).AddItem "4 - vbDashDotDot"
    Me.cboValues(1).ItemData(Me.cboValues(1).NewIndex) = 4
    Me.cboValues(1).AddItem "5 - vbInvisible"
    Me.cboValues(1).ItemData(Me.cboValues(1).NewIndex) = 5
    Me.cboValues(1).AddItem "6 - vbInsideSolid"
    Me.cboValues(1).ItemData(Me.cboValues(1).NewIndex) = 6
    
    'Load the FillStyle values into cblValues(2)
    Me.cboValues(2).AddItem "0 - vbFSSolid"
    Me.cboValues(2).ItemData(Me.cboValues(2).NewIndex) = 0
    Me.cboValues(2).AddItem "1 - vbFSTransparent"
    Me.cboValues(2).ItemData(Me.cboValues(2).NewIndex) = 1
    Me.cboValues(2).AddItem "2 - vbFSHorizontalLine"
    Me.cboValues(2).ItemData(Me.cboValues(2).NewIndex) = 2
    Me.cboValues(2).AddItem "3 - vbFSVerticalLine"
    Me.cboValues(2).ItemData(Me.cboValues(2).NewIndex) = 3
    Me.cboValues(2).AddItem "4 - vbFSUpwardDiagonal"
    Me.cboValues(2).ItemData(Me.cboValues(2).NewIndex) = 4
    Me.cboValues(2).AddItem "5 - vbFSDownwardDiagonal"
    Me.cboValues(2).ItemData(Me.cboValues(2).NewIndex) = 5
    Me.cboValues(2).AddItem "6 - vbFSCross"
    Me.cboValues(2).ItemData(Me.cboValues(2).NewIndex) = 6
    Me.cboValues(2).AddItem "7 - vbFSDiagonalCross"
    Me.cboValues(2).ItemData(Me.cboValues(2).NewIndex) = 7
    
    Me.cboValues(0).ListIndex = 0
    Me.cboValues(1).ListIndex = 0
    Me.cboValues(2).ListIndex = 0
End Sub

Private Sub txtWidth_Change()
    'If the user causes an invalid value to be placed _
        into DrawWidth, beep and set it to 1
    If Not IsNumeric(txtWidth.Text) Or Val(txtWidth.Text) < 0 Then
        Beep
        txtWidth.Text = 1
    End If
End Sub

Private Sub txtWidth_GotFocus()
    'Select on entry
    txtWidth.SelStart = 0
    txtWidth.SelLength = Len(txtWidth.Text)
End Sub
