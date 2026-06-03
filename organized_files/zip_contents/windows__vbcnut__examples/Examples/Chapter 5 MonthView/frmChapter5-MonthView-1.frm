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
   Begin MSComCtl2.MonthView mvwMain 
      Height          =   2370
      Left            =   1020
      TabIndex        =   0
      Top             =   420
      Width           =   2700
      _ExtentX        =   4763
      _ExtentY        =   4180
      _Version        =   393216
      ForeColor       =   -2147483630
      BackColor       =   -2147483633
      Appearance      =   1
      StartOfWeek     =   24444929
      CurrentDate     =   36323
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
'For this example, create the following controls: _
    a MonthView Control named mvwMain

Dim lblMain As Label

Private Sub Form_Load()
    Me.Caption = "MonthView"
    Me.mvwMain.ShowToday = True
    Me.mvwMain.ShowWeekNumbers = True
    
    'Create and Set up lblMain
    Set lblMain = Me.Controls.Add("vb.label", "lblMain", Me)
    lblMain.Caption = ""
    lblMain.Visible = True
End Sub

Private Sub Form_MouseMove(Button As Integer, Shift As Integer, X As Single, Y As Single)
    'Here we just want to clear the label if the user _
        moves the mouse pointer out of the MonthView Control
    lblMain.Caption = ""
End Sub

Private Sub Form_Resize()
    Dim sngWidth As Single
    Dim sngHeight As Single
    
    'We want the label over the MonthView Control
    lblMain.Move 120, 120, Me.ScaleWidth - 240, 255
    Me.mvwMain.Move 120, 495
    
    'Now that the controls are positioned, we need to _
        check if the form is too small for the number _
        of months displayed, or big enough to allow more _
        months to be displayed
    Do While Me.ScaleHeight < Me.mvwMain.Height + 615
        If Me.mvwMain.MonthRows = 1 Then _
            Exit Do
        Me.mvwMain.MonthRows = Me.mvwMain.MonthRows - 1
    Loop
    
    Do While Me.ScaleWidth < Me.mvwMain.Width + 240
        If Me.mvwMain.MonthColumns = 1 Then _
            Exit Do
        Me.mvwMain.MonthColumns = Me.mvwMain.MonthColumns - 1
    Loop
    
    Do While Me.ScaleHeight > Me.mvwMain.Height + 615
        'We need to make sure we don’t allow the total _
            months to exceed 12 or we’ll generate an error
        If Me.mvwMain.MonthColumns * (Me.mvwMain.MonthRows + 1) <= 12 Then
            Me.mvwMain.ComputeControlSize Me.mvwMain.MonthRows + 1, Me.mvwMain.MonthColumns, sngWidth, sngHeight
        Else
            Exit Do
        End If
        If Me.ScaleHeight > sngHeight + 615 Then
            Me.mvwMain.MonthRows = Me.mvwMain.MonthRows + 1
        Else
            Exit Do
        End If
    Loop
    
    Do While Me.ScaleWidth > Me.mvwMain.Width + 240
        If (Me.mvwMain.MonthColumns + 1) * Me.mvwMain.MonthRows <= 12 Then
            Me.mvwMain.ComputeControlSize Me.mvwMain.MonthRows, Me.mvwMain.MonthColumns + 1, sngWidth, sngHeight
        Else
            Exit Do
        End If
        If Me.ScaleWidth > sngWidth + 240 Then
            Me.mvwMain.MonthColumns = Me.mvwMain.MonthColumns + 1
        Else
            Exit Do
        End If
    Loop
End Sub

Private Sub mvwMain_GetDayBold(ByVal StartDate As Date, ByVal Count As Integer, State() As Boolean)
    Dim iCtr As Integer
    
    'Here We’ll make the weekends bold. The DateAdd _
        function allows us to calculate the date through _
        the range of displayed dates.
    For iCtr = 0 To Count - 1
        If Weekday(DateAdd("d", iCtr, StartDate)) = vbSaturday _
        Or Weekday(DateAdd("d", iCtr, StartDate)) = vbSunday Then _
            State(iCtr) = True
    Next iCtr
End Sub

Private Sub mvwMain_MouseMove(Button As Integer, Shift As Integer, X As Single, Y As Single)
    Dim dtVar As Date
    
    'This code would never exist in a final _
        application. It’s here to help explain the various _
        values returned by HitTest
    Select Case mvwMain.HitTest(X, Y, dtVar)
        Case mvwCalendarBack
            lblMain.Caption = "mvwCalendarBack"
        Case mvwCalendarDate
            lblMain.Caption = "mvwCalendarDate: " & Format$(dtVar, "Short Date")
        Case mvwCalendarDateNext
            lblMain.Caption = "mvwCalendarDateNext"
        Case mvwCalendarDatePrev
            lblMain.Caption = "mvwCalendarDatePrev"
        Case mvwCalendarDay
            lblMain.Caption = "mvwCalendarDay"
        Case mvwCalendarWeekNum
            lblMain.Caption = "mvwWeekNum"
        Case mvwNoWhere
            lblMain.Caption = "mvwNoWhere"
        Case mvwTitleBack
            lblMain.Caption = "mvwTitleBack"
        Case mvwTitleBtnNext
            lblMain.Caption = "mvwTitleBtnNext"
        Case mvwTitleBtnNext
            lblMain.Caption = "mvwTitleBtnNext"
        Case mvwTitleBtnPrev
            lblMain.Caption = "mvwTitleBtnPrev"
        Case mvwTitleMonth
            lblMain.Caption = "mvwTitleMonth"
        Case mvwTitleYear
            lblMain.Caption = "mvwTitleYear"
        Case mvwTodayLink
            lblMain.Caption = "mvwTodayLink"
    End Select
End Sub

