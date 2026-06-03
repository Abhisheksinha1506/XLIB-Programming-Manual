VERSION 5.00
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Object = "{3B7C8863-D78F-101B-B9B5-04021C009402}#1.2#0"; "RICHTX32.OCX"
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
   Begin RichTextLib.RichTextBox rtbMain 
      Height          =   795
      Left            =   1620
      TabIndex        =   0
      Top             =   1200
      Width           =   1515
      _ExtentX        =   2672
      _ExtentY        =   1402
      _Version        =   393217
      Enabled         =   -1  'True
      TextRTF         =   $"frmChapter5-RichTextBox-1.frx":0000
   End
   Begin VB.Menu mnuFileTop 
      Caption         =   ""
      Begin VB.Menu mnuFile 
         Caption         =   ""
         Index           =   0
      End
   End
   Begin VB.Menu mnuFormatTop 
      Caption         =   ""
      Begin VB.Menu mnuFormat 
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
    a RichTextBox control named rtbMain _
    a CommonDialog control named cdlMain _
    a Menu named mnuFileTop with a child menu named _
        mnuFile with an Index of 0 _
    a Menu named mnuFormatTop with a child Menu named _
        mnuFormat with an Index of 0

Private Enum eFormat
    fmtFont
    fmtBold
    fmtItalic
    fmtUnderline
    fmtColor
End Enum

Private Enum eFile
    filNew
    filOpen
    filSave
    filSaveAs
    filSeparator
    filExit
End Enum

Private Sub Form_Load()
    'Set up menus and controls
    mnuFileTop.Caption = "&File"
    mnuFile(0).Caption = "&New"
    Load mnuFile(1)
    mnuFile(1).Caption = "&Open ..."
    Load mnuFile(2)
    mnuFile(2).Caption = "&Save ..."
    Load mnuFile(3)
    mnuFile(3).Caption = "Save &As ..."
    Load mnuFile(4)
    mnuFile(4).Caption = "-"
    Load mnuFile(5)
    mnuFile(5).Caption = "E&xit"
    mnuFormatTop.Caption = "F&ormat"
    mnuFormat(0).Caption = "&Font ..."
    Load mnuFormat(1)
    mnuFormat(1).Caption = "&Bold"
    Load mnuFormat(2)
    mnuFormat(2).Caption = "&Italic"
    Load mnuFormat(3)
    mnuFormat(3).Caption = "&Underline"
    Load mnuFormat(4)
    mnuFormat(4).Caption = "&Color ..."
    
    Me.rtbMain.Text = ""
    Me.Caption = "RichTextBox Example"
End Sub

Private Sub Form_Resize()
    If Me.ScaleHeight < 600 Or Me.ScaleWidth < 600 Then
        Exit Sub
    End If
    
    Me.rtbMain.Move 120, 120, Me.ScaleWidth - 240, Me.ScaleHeight - 240
End Sub

Private Sub mnuFormatTop_Click()
    Dim iCtr As Integer
    Dim sProp As String
    
    'If these were visible more often, I'd move this _
        logic to the SelChange event for rtbMain
    For iCtr = 1 To 3
        Select Case iCtr
            Case fmtBold
                sProp = "SelBold"
            Case fmtItalic
                sProp = "SelItalic"
            Case fmtUnderline
                sProp = "SelUnderline"
        End Select
        If CallByName(Me.rtbMain, sProp, VbGet) Or IsNull(CallByName(Me.rtbMain, sProp, VbGet)) Then
            mnuFormat(iCtr).Checked = True
        Else
            mnuFormat(iCtr).Checked = False
        End If
    Next iCtr
End Sub

Private Sub mnuFormat_Click(Index As Integer)
    Dim sProp As String
    
    On Error Resume Next
    
    Select Case Index
        Case fmtBold, fmtItalic, fmtUnderline
            Select Case Index
                Case fmtBold
                    sProp = "SelBold"
                Case fmtItalic
                    sProp = "SelItalic"
                Case fmtUnderline
                    sProp = "SelUnderline"
            End Select
            If mnuFormat(Index).Checked Then
                CallByName Me.rtbMain, sProp, VbLet, False
            Else
                CallByName Me.rtbMain, sProp, VbLet, True
            End If
        Case fmtFont
            'Although if/then is slightly faster than _
                the IIF function, this is more legible here
            Me.cdlMain.Flags = cdlCFBoth + cdlCFEffects
            Me.cdlMain.FontBold = IIf(IsNull(Me.rtbMain.SelBold), False, Me.rtbMain.SelBold)
            Me.cdlMain.FontItalic = IIf(IsNull(Me.rtbMain.SelItalic), False, Me.rtbMain.SelItalic)
            Me.cdlMain.FontName = IIf(IsNull(Me.rtbMain.SelFontName), "", Me.rtbMain.SelFontName)
            Me.cdlMain.FontSize = IIf(IsNull(Me.rtbMain.SelFontSize), 0, Me.rtbMain.SelFontSize)
            Me.cdlMain.Color = IIf(IsNull(Me.rtbMain.SelColor), 0, Me.rtbMain.SelColor)
            Me.cdlMain.FontStrikethru = IIf(IsNull(Me.rtbMain.SelStrikeThru), False, Me.rtbMain.SelStrikeThru)
            Me.cdlMain.FontUnderline = IIf(IsNull(Me.rtbMain.SelUnderline), False, Me.rtbMain.SelUnderline)
            Me.cdlMain.ShowFont
            If Not Err.Number Then
                Me.rtbMain.SelBold = Me.cdlMain.FontBold
                Me.rtbMain.SelItalic = Me.cdlMain.FontItalic
                Me.rtbMain.SelFontName = Me.cdlMain.FontName
                Me.rtbMain.SelFontSize = Me.cdlMain.FontSize
                Me.rtbMain.SelColor = Me.cdlMain.Color
                Me.rtbMain.SelStrikeThru = Me.cdlMain.FontStrikethru
                Me.rtbMain.SelUnderline = Me.cdlMain.FontUnderline
            End If
        Case fmtColor
            Me.cdlMain.Flags = cdlCCRGBInit
            Me.cdlMain.Color = IIf(IsNull(Me.rtbMain.SelColor), 0, Me.rtbMain.SelColor)
            Me.cdlMain.ShowColor
            Me.rtbMain.SelColor = Me.cdlMain.Color
    End Select
End Sub

Private Sub mnuFile_Click(Index As Integer)
    On Error Resume Next
    
    Select Case Index
        Case filNew
            Me.rtbMain.Text = ""
        Case filOpen
            Me.cdlMain.Filter = "Rich Text (*.rtf)|*.rtf”" & "|Text (*.txt)|*.txt"
            Me.cdlMain.Flags = cdlOFNFileMustExist + cdlOFNHideReadOnly
            Me.cdlMain.ShowOpen
            If Not Err.Number Then
                Me.rtbMain.LoadFile Me.cdlMain.FileName, IIf(LCase$(Right$( _
                Me.cdlMain.FileName, 4)) = ".txt", rtfText, rtfRTF)
                Me.rtbMain.Tag = Me.cdlMain.FileName
            End If
        Case filSave, filSaveAs
            Me.cdlMain.FileName = Me.rtbMain.Tag
            If Me.rtbMain.Tag = "" Or Index = filSaveAs Then
                Me.cdlMain.Filter = "Rich Text (*.rtf)|*.rtf" & "|Text (*.txt)|*.txt"
                Me.cdlMain.Flags = cdlOFNOverwritePrompt + cdlOFNPathMustExist + cdlOFNHideReadOnly
                Me.cdlMain.ShowSave
            End If
            If Not Err.Number Then
                If LCase$(Right$(Me.cdlMain.FileName, 4)) = ".txt" Then _
                    If MsgBox("Saving as text will lose all formatting. " & "Save anyway?", vbYesNo) = vbNo Then _
                        Exit Sub
                Me.rtbMain.SaveFile Me.cdlMain.FileName, IIf(LCase$(Right$(Me.cdlMain.FileName, 4)) = ".txt", rtfText, rtfRTF)
                Me.rtbMain.Tag = Me.cdlMain.FileName
            End If
        Case filExit
            Unload Me
    End Select
End Sub
