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
   Begin MSComCtl2.DTPicker dtpMain 
      Height          =   795
      Left            =   1620
      TabIndex        =   0
      Top             =   1200
      Width           =   1515
      _ExtentX        =   2672
      _ExtentY        =   1402
      _Version        =   393216
      Format          =   24444929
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
    a DTPicker control named dtpMain

Private vmHolidays() As Variant

Private Sub Form_Load()
    'We need to load the Holiday Array
    GetHolidays
    
    Me.Caption = "DTPicker Demo"
    
    'We'll use the X as a callback field for the Holiday
    Me.dtpMain.CustomFormat = "M/d/yyyy X"
    Me.dtpMain.Format = dtpCustom
End Sub

Private Sub Form_Resize()
    If Me.ScaleHeight < 555 Or Me.ScaleWidth < 1335 Then _
        Exit Sub
    
    Me.dtpMain.Move 120, 120, Me.ScaleWidth - 240, 315
End Sub
Private Sub dtpMain_Format(ByVal CallbackField As String, FormattedString As String)
    Dim iCtr As Integer
    
    'We actually don't need this here since we have _
        only one callback field
    If CallbackField <> "X" Then _
        Exit Sub
    
    'If the Month and Day match the array, populate _
        the callback field
    For iCtr = 0 To UBound(vmHolidays)
        If vmHolidays(iCtr, 0) = Me.dtpMain.Month And vmHolidays(iCtr, 1) = Me.dtpMain.Day Then
            FormattedString = vmHolidays(iCtr, 2)
            Exit For
        End If
    Next iCtr
End Sub

Private Sub dtpMain_FormatSize(ByVal CallbackField As String, Size As Integer)
    Dim iCtr As Integer
    Dim iSize As Integer
    
    'We actually don't need this here since we have _
        only one callback field
    If CallbackField <> "X" Then _
        Exit Sub
    
    'We'll just set the size to the length of _
    the longest holiday name in the array
    For iCtr = 0 To UBound(vmHolidays)
        If Len(vmHolidays(iCtr, 2)) > iSize Then _
            iSize = Len(vmHolidays(iCtr, 2))
    Next iCtr
    Size = iSize
End Sub

Private Sub GetHolidays()
    'In this demo we'll only use simple holidays. _
        We would need much more logic to handle complex _
        holidays, but that would be beyond the DTPicker _
        control.
    ReDim vmHolidays(5, 2)
    
    vmHolidays(0, 0) = 1
    vmHolidays(0, 1) = 1
    vmHolidays(0, 2) = "New Year's Day"
    vmHolidays(1, 0) = 2
    vmHolidays(1, 1) = 15
    vmHolidays(1, 2) = "Valentine's Day"
    vmHolidays(2, 0) = 4
    vmHolidays(2, 1) = 15
    vmHolidays(2, 2) = "Tax Day"
    vmHolidays(3, 0) = 7
    vmHolidays(3, 1) = 4
    vmHolidays(3, 2) = "Independence Day"
    vmHolidays(4, 0) = 10
    vmHolidays(4, 1) = 31
    vmHolidays(4, 2) = "Halloween"
    vmHolidays(5, 0) = 12
    vmHolidays(5, 1) = 25
    vmHolidays(5, 2) = "Christmas"
End Sub
