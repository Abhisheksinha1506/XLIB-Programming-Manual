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
   Begin MSComctlLib.Slider sldInterval 
      Height          =   630
      Left            =   1620
      TabIndex        =   0
      Top             =   1260
      Width           =   1515
      _ExtentX        =   2672
      _ExtentY        =   1111
      _Version        =   393216
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

'For this example, create the following controls: _
    a Slider (part of MSCOMCTL.OCX) named sldInterval

Private WithEvents cmdExit As CommandButton
Attribute cmdExit.VB_VarHelpID = -1
Private maSlider(10, 1) As Variant

Public Property Get Interval() As Integer
    'This would allow another form or module to retrieve _
        the Interval
    Interval = maSlider(sldInterval.Value, 1)
End Property

Private Sub cmdExit_Click()
    'Once again, by hiding the form instead of closing it, _
        another form or module can retrieve the interval
    Me.Hide
    
    'However, since this is currently a stand-alone example, I'll unload it
    Unload Me
End Sub

Private Sub Form_Load()
    'Create and/or set up controls
    Set cmdExit = Me.Controls.Add("vb.commandbutton", "cmdExit", Me)
    cmdExit.Visible = True
    cmdExit.Caption = "E&xit"
    
    Me.sldInterval.TickStyle = sldTopLeft
    Me.sldInterval.Min = 0
    Me.sldInterval.Max = 10
    Me.sldInterval.SmallChange = 1
    Me.sldInterval.LargeChange = 2
    Me.sldInterval.TickFrequency = 1
    Me.sldInterval.TextPosition = sldAboveLeft
    
    Me.Caption = "Slider Example"
    Me.Move Me.Left, Me.Top, 4770, 1755
    
    'Initialize Interval Array
    maSlider(0, 0) = 0
    maSlider(0, 1) = "Constant"
    maSlider(1, 0) = 1
    maSlider(1, 1) = "Every Second"
    maSlider(2, 0) = 2
    maSlider(2, 1) = "Every Two Seconds"
    maSlider(3, 0) = 5
    maSlider(3, 1) = "Every Five Seconds"
    maSlider(4, 0) = 10
    maSlider(4, 1) = "Every Ten Seconds"
    maSlider(5, 0) = 15
    maSlider(5, 1) = "Every Fifteen Seconds"
    maSlider(6, 0) = 30
    maSlider(6, 1) = "Every Thirty Seconds"
    maSlider(7, 0) = 60
    maSlider(7, 1) = "Every Minute"
    maSlider(8, 0) = 300
    maSlider(8, 1) = "Every Five Minutes"
    maSlider(9, 0) = 900
    maSlider(9, 1) = "Every Fifteen Minutes"
    maSlider(9, 0) = 3600
    maSlider(9, 1) = "Every Hour"
    maSlider(10, 0) = 7200
    maSlider(10, 1) = "Every Two Hours"
    
    UpdateSlider
End Sub

Private Sub Form_Resize()
    If Me.ScaleWidth < 1335 Or Me.ScaleHeight < 1250 Then _
        Exit Sub
    
    Me.sldInterval.Move 120, 120, Me.ScaleWidth - 240
    cmdExit.Move Me.ScaleWidth - 1215, Me.ScaleHeight - 495, 1095, 375
End Sub

Private Sub sldInterval_Change()
    UpdateSlider
End Sub

Private Sub sldInterval_Scroll()
    UpdateSlider
End Sub

Private Sub UpdateSlider()
    Me.sldInterval.Text = maSlider(sldInterval.Value, 1)
End Sub
