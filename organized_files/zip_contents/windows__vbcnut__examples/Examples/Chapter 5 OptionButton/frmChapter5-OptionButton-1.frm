VERSION 5.00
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
   Begin VB.OptionButton optReportType 
      Caption         =   "Option1"
      Height          =   495
      Index           =   0
      Left            =   1740
      TabIndex        =   1
      Top             =   1380
      Width           =   1215
   End
   Begin VB.ComboBox cboCustomReports 
      Height          =   315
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
    a ComboBox named cboCustomReports with the Style _
        property set to 2 - Dropdown List _
    an OptionButton named optReportType with the _
        Index property set to zero (0)

Dim fraReportParameters As Frame
Dim fraDestination As Frame
Dim chkSubTotals As CheckBox
Dim WithEvents cmdPrint As CommandButton
Attribute cmdPrint.VB_VarHelpID = -1
Dim optDisplay As OptionButton
Dim optPrinter As OptionButton

'This enumeration makes the later code more readable
Private Enum ReportType
    rptDetail = 0
    rptSummary = 1
    rptCustom = 2
End Enum

Private Sub Form_Load()
    Dim iCtr As Integer
    
    'Create Controls and set Properties
    Set fraReportParameters = Me.Controls.Add("vb.frame", "fraReportParameters", Me)
    fraReportParameters.Visible = True
    fraReportParameters.TabIndex = 0
    fraReportParameters.Caption = "Report Parameters"
    
    Set fraDestination = Me.Controls.Add("vb.frame", "fraDestination", Me)
    fraDestination.Visible = True
    fraDestination.TabIndex = 1
    fraDestination.Caption = "Destination"
    
    For iCtr = 0 To 2
        If iCtr > 0 Then _
            Load Me.optReportType(iCtr)
        
        Set Me.optReportType(iCtr).Container = fraReportParameters
        Me.optReportType(iCtr).Visible = True
        Me.optReportType(iCtr).TabIndex = 1 + iCtr
    Next iCtr
    
    Me.optReportType(rptDetail).Caption = "Detail Report"
    Me.optReportType(rptSummary).Caption = "Summary Report"
    Me.optReportType(rptCustom).Caption = "Custom Report"
    
    Set chkSubTotals = Me.Controls.Add("vb.checkbox", "chkSubTotals", fraReportParameters)
    chkSubTotals.Visible = True
    chkSubTotals.Caption = "Calculate Subtotals?"
    chkSubTotals.TabIndex = Me.optReportType(rptSummary).TabIndex + 1
    
    Set Me.cboCustomReports.Container = fraReportParameters
    Me.cboCustomReports.AddItem "Sales by Account"
    Me.cboCustomReports.AddItem "Sales by Month"
    Me.cboCustomReports.ListIndex = 0
    Me.cboCustomReports.TabIndex = Me.optReportType(rptCustom).TabIndex + 1
    
    UpdateForm
    
    Set optDisplay = Me.Controls.Add("vb.optionbutton", "optDisplay", fraDestination)
    optDisplay.Visible = True
    optDisplay.Caption = "Display"
    optDisplay.TabIndex = fraDestination.TabIndex + 1
    
    Set optPrinter = Me.Controls.Add("vb.optionbutton", "optPrinter", fraDestination)
    optPrinter.Visible = True
    optPrinter.Caption = "Printer"
    optPrinter.TabIndex = optDisplay.TabIndex + 1
    
    Set cmdPrint = Me.Controls.Add("vb.commandbutton", "cmdPrint", Me)
    cmdPrint.Visible = True
    cmdPrint.Caption = "Print"
    cmdPrint.Default = True
    
    Me.Caption = "OptionButton"
    Me.Move Me.Left, Me.Top, 4450, 3800
    
    'Make the Detail Report the default report
    Me.optReportType(rptDetail).Value = True
    
    'Make the Display Button the default destination
    optDisplay.Value = True
End Sub

Private Sub Form_Resize()
    Dim iCtr As Integer
    
    If Me.ScaleWidth < 4300 Or Me.ScaleHeight < 3350 Then _
        Exit Sub
        
    fraReportParameters.Move 120, 120, Me.ScaleWidth - 240, Me.ScaleHeight - 1605
    For iCtr = 0 To Me.optReportType.UBound
        Me.optReportType(iCtr).Move 120, 240 + 120 * (iCtr + 1) + 315 * iCtr, 1815, 315
        If iCtr = 1 Then
            chkSubTotals.Move 2055, 240 + 120 * (iCtr + 1) + 315 * iCtr, 1815, 315
        ElseIf iCtr = 2 Then
            Me.cboCustomReports.Move 2055, 240 + 120 * (iCtr + 1) + 315 * iCtr, 1815
        End If
    Next iCtr
    
    fraDestination.Move 120, Me.ScaleHeight - 1425, Me.ScaleWidth - 240, 795
    optDisplay.Move 120, 360, 1815, 315
    optPrinter.Move 2055, 360, 1815, 315
    cmdPrint.Move Me.ScaleWidth - 1215, Me.ScaleHeight - 495, 1095, 375
End Sub

Private Sub optReportType_Click(Index As Integer)
    'Any time the user changes the option, we need to _
        enable/disable other controls on the form
    UpdateForm
End Sub

Private Sub cmdPrint_Click()
    Dim sMessage As String
    
    'Just to make sure it all worked
    sMessage = "Send a "
    
    Select Case True
        Case Me.optReportType(rptDetail).Value
            sMessage = sMessage & "Detail Report "
        Case Me.optReportType(rptSummary).Value
            sMessage = sMessage & "Summary Report, With"
        
            If chkSubTotals.Value <> vbChecked Then _
                sMessage = sMessage & "out"
            
            sMessage = sMessage & " Subtotals "
        Case Me.optReportType(rptCustom).Value
            sMessage = sMessage & Me.cboCustomReports.Text
            sMessage = sMessage & " Custom Report "
    End Select
    
    If optDisplay.Value = True Then
        sMessage = sMessage & "to the Display."
    Else
        sMessage = sMessage & "to the Printer."
    End If
    
    MsgBox sMessage
End Sub

Private Sub UpdateForm()
    Select Case True
        Case optReportType(rptDetail).Value
            'If the Detail Report was selected, disable other _
                form elements
            chkSubTotals.Enabled = False
            cboCustomReports.Enabled = False
        Case optReportType(rptSummary).Value
            'If the Summary Report was selected, enable only _
                the Subtotals checkbox
            chkSubTotals.Enabled = True
            cboCustomReports.Enabled = False
        Case optReportType(rptCustom).Value
            'If the Custom Report was selected, enable only _
                the custom report selector combo
            chkSubTotals.Enabled = False
            cboCustomReports.Enabled = True
    End Select
End Sub

Private Sub Option1_Click(Index As Integer)

End Sub
