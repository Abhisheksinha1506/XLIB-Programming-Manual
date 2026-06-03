VERSION 5.00
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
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
   Begin MSComDlg.CommonDialog cdlMain 
      Left            =   2100
      Top             =   1380
      _ExtentX        =   847
      _ExtentY        =   847
      _Version        =   393216
   End
   Begin VB.TextBox txtMain 
      Height          =   495
      Left            =   1740
      MultiLine       =   -1  'True
      TabIndex        =   1
      Text            =   "frmChapter5-CommonDialog-1.frx":0000
      Top             =   1380
      Width           =   1215
   End
   Begin VB.CommandButton cmdMain 
      Caption         =   "Command1"
      Height          =   495
      Index           =   0
      Left            =   1740
      TabIndex        =   0
      Top             =   1380
      Width           =   1215
   End
   Begin VB.Menu mnuFileTop 
      Caption         =   ""
      Begin VB.Menu mnuFile 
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
    a menu named mnuFileTop _
        with 1 child named mnuFile(0) _
    a CommandButton called cmdMain(0) _
    a TextBox named txtMain with MultiLine set to True _
    a CommonDialog called cdlMain

Private Sub Form_Load()
    'Set up form
    Me.Caption = "CommonDialog Sample"
    
    'Set up CommandButtons
    Load cmdMain(1)
    Me.cmdMain(1).Visible = True
    Me.cmdMain(0).Caption = "Fon&t"
    Me.cmdMain(0).TabIndex = 1
    Me.cmdMain(1).Caption = "&Color"
    Me.cmdMain(0).TabIndex = 2
    
    'Set up menu
    Load mnuFile(1)
    Load mnuFile(2)
    Load mnuFile(3)
    Load mnuFile(4)
    Load mnuFile(5)
    Load mnuFile(6)
    Load mnuFile(7)
    Load mnuFile(8)
    Me.mnuFileTop.Caption = "&File"
    Me.mnuFile(0).Caption = "&New"
    Me.mnuFile(1).Caption = "&Open..."
    Me.mnuFile(2).Caption = "&Save"
    Me.mnuFile(3).Caption = "Save &As..."
    Me.mnuFile(4).Caption = "-"
    Me.mnuFile(5).Caption = "&Print..."
    Me.mnuFile(6).Caption = "Print Set&up..."
    Me.mnuFile(7).Caption = "-"
    Me.mnuFile(8).Caption = "E&xit"
    
    'Set up TextBox
    Me.txtMain.Text = ""
    Me.txtMain.TabIndex = 0
    
    'Set up CommonDialog
    Me.cdlMain.CancelError = True
    
    'Change form size
    Me.Height = 3465
    Me.Width = 4710
End Sub

Private Sub Form_Resize()
    'We want to make sure there is room for the TextBox _
        and CommandButtons before we resize.
    If Me.ScaleHeight < 1060 Or Me.ScaleWidth < 2550 Then
        Exit Sub
    End If
    
    'We will put a 120 twip border around all controls
    Me.txtMain.Move 120, 120, Me.ScaleWidth - 240, Me.ScaleHeight - 735
    Me.cmdMain(0).Move Me.ScaleWidth - 2430, Me.ScaleHeight - 495, 1095, 375
    Me.cmdMain(1).Move Me.ScaleWidth - 1215, Me.ScaleHeight - 495, 1095, 375
End Sub

Private Sub mnuFile_Click(Index As Integer)
    'We need an error handler because the CommonDialog _
        CancelError property is set to True
    On Error GoTo mnuFile_Click_Error
    
    Select Case Index
    Case 0
        'New - We just want to clear the TextBox and _
            adjust the CommonDialog and Form caption _
            since there is no current file.
        Me.txtMain.Text = ""
        Me.cdlMain.FileName = ""
        Me.Caption = "CommonDialog Sample"
    Case 1
        'Open
        Me.cdlMain.DefaultExt = "txt"
        Me.cdlMain.Filter = "Text Files (*.txt)|*.txt"
        Me.cdlMain.Flags = cdlOFNHideReadOnly + cdlOFNFileMustExist + cdlOFNPathMustExist
        Me.cdlMain.ShowOpen
        'Open the file
        'The actual logic to get the file contents _
            into the TextBox does not apply to _
            the CommonDialog control
        MsgBox Me.cdlMain.FileTitle & " opened"
        Me.Caption = "CommonDialog - " & Me.cdlMain.FileTitle
    Case 2
        'Save. If there is no value in the FileName _
            property, we need to show the dialog; _
            otherwise, we can just save
        If Me.cdlMain.FileName = "" Then
            Me.cdlMain.DefaultExt = "txt"
            Me.cdlMain.Filter = "Text Files (*.txt)|*.txt"
            Me.cdlMain.Flags = cdlOFNHideReadOnly + cdlOFNFileMustExist + cdlOFNPathMustExist
            Me.cdlMain.ShowSave
        End If
        'Save the file
        'The actual logic to save the textbox _
        contents into the file does not apply to _
        the CommonDialog control
        MsgBox Me.cdlMain.FileTitle & " saved"
        Me.Caption = "CommonDialog - " & Me.cdlMain.FileTitle
    Case 3
        'Save As—We prompt regardless
        Me.cdlMain.DefaultExt = "txt"
        Me.cdlMain.Filter = "Text Files (*.txt)|*.txt"
        Me.cdlMain.Flags = cdlOFNHideReadOnly + cdlOFNFileMustExist + cdlOFNPathMustExist
        Me.cdlMain.ShowSave
        'Save the file. The actual logic to save the _
            textbox contents into the file does not _
            apply to the CommonDialog control
        MsgBox Me.cdlMain.FileTitle & " saved"
        Me.Caption = "CommonDialog - " & Me.cdlMain.FileTitle
    Case 5
        'Print
        Me.cdlMain.Flags = cdlPDAllPages
        Me.cdlMain.ShowPrinter
        MsgBox "Printer Selected"
    Case 6
        'Print Setup
        Me.cdlMain.Flags = cdlPDPrintSetup
        Me.cdlMain.ShowPrinter
        MsgBox "Printer Setup"
    Case 8
        Unload Me
    Case 4, 7
        'Separators - do nothing
    End Select
    
    Exit Sub
    
mnuFile_Click_Error:
    'For normal error handling, pressing the Cancel _
        button generates the 32755 - cdlCancel error
    MsgBox "Operation Cancelled"
    Exit Sub
End Sub

Private Sub cmdMain_Click(Index As Integer)
    On Error GoTo cmdMain_Click_Error
    
    Select Case Index
        Case 0
            'Font - Get all the font properties from the _
                TextBox into the CommonDialog's defaults
            Me.cdlMain.FontName = Me.txtMain.FontName
            Me.cdlMain.FontSize = Me.txtMain.FontSize
            Me.cdlMain.FontBold = Me.txtMain.FontBold
            Me.cdlMain.FontItalic = Me.txtMain.FontItalic
            Me.cdlMain.FontStrikethru = Me.txtMain.FontStrikethru
            Me.cdlMain.FontUnderline = Me.txtMain.FontUnderline
            Me.cdlMain.Color = Me.txtMain.ForeColor
            Me.cdlMain.Flags = cdlCFBoth + cdlCFANSIOnly + cdlCFEffects
            Me.cdlMain.ShowFont
            
            'OK selected - set the properties from the _
                CommonDialog to the TextBox
            Me.txtMain.FontName = Me.cdlMain.FontName
            Me.txtMain.FontSize = Me.cdlMain.FontSize
            Me.txtMain.FontBold = Me.cdlMain.FontBold
            Me.txtMain.FontItalic = Me.cdlMain.FontItalic
            Me.txtMain.FontStrikethru = Me.cdlMain.FontStrikethru
            Me.txtMain.FontUnderline = Me.cdlMain.FontUnderline
            Me.txtMain.ForeColor = Me.cdlMain.Color
            MsgBox "Font changed"
        Case 1
            'Color - Get the BackColor of the TextBox _
                into the default Color in the CommonDialog
            Me.cdlMain.Color = Me.txtMain.BackColor
            Me.cdlMain.Flags = cdlCCRGBInit
            Me.cdlMain.ShowColor
            'OK selected. Set the BackColor of the _
                TextBox as defined by the CommonDialog _
                selection
            Me.txtMain.BackColor = Me.cdlMain.Color
            MsgBox "Color Changed"
    End Select
    
    Exit Sub

cmdMain_Click_Error:
    'For normal error handling, pressing the Cancel _
        button generates the 32755–cdlCancel error
    MsgBox "Operation Cancelled"
    Exit Sub
End Sub

