VERSION 5.00
Object = "{F9043C88-F6F2-101A-A3C9-08002B2F49FB}#1.2#0"; "COMDLG32.OCX"
Object = "{6B7E6392-850A-101B-AFC0-4210102A8DA7}#1.3#0"; "COMCTL32.OCX"
Begin VB.Form frmY2K1 
   AutoRedraw      =   -1  'True
   BackColor       =   &H00C0C0C0&
   BorderStyle     =   1  'Fixed Single
   Caption         =   "Year 2000 Mini Code Scanner"
   ClientHeight    =   5490
   ClientLeft      =   45
   ClientTop       =   1065
   ClientWidth     =   6225
   BeginProperty Font 
      Name            =   "MS Sans Serif"
      Size            =   9.75
      Charset         =   0
      Weight          =   400
      Underline       =   0   'False
      Italic          =   0   'False
      Strikethrough   =   0   'False
   EndProperty
   Icon            =   "Y2K1.frx":0000
   LinkTopic       =   "Form1"
   MaxButton       =   0   'False
   PaletteMode     =   1  'UseZOrder
   ScaleHeight     =   5490
   ScaleWidth      =   6225
   Begin VB.CommandButton cmdHelp 
      Caption         =   "Help"
      Height          =   375
      Left            =   360
      TabIndex        =   22
      Top             =   4320
      Width           =   975
   End
   Begin VB.PictureBox SSFrame1 
      Height          =   5130
      Left            =   120
      ScaleHeight     =   5070
      ScaleWidth      =   5835
      TabIndex        =   0
      Top             =   0
      Width           =   5895
      Begin MSComDlg.CommonDialog cdlgOpen 
         Left            =   2925
         Top             =   4785
         _ExtentX        =   847
         _ExtentY        =   847
         _Version        =   393216
         MaxFileSize     =   10240
      End
      Begin VB.CommandButton Command2 
         Caption         =   "SString"
         Height          =   375
         Left            =   3240
         TabIndex        =   24
         Top             =   4320
         Width           =   975
      End
      Begin VB.CommandButton Command1 
         Caption         =   "SSubs"
         Height          =   375
         Left            =   1680
         TabIndex        =   23
         Top             =   4320
         Width           =   975
      End
      Begin VB.CommandButton cmdStop 
         Caption         =   "Stop"
         Enabled         =   0   'False
         BeginProperty Font 
            Name            =   "MS Sans Serif"
            Size            =   12
            Charset         =   0
            Weight          =   400
            Underline       =   0   'False
            Italic          =   0   'False
            Strikethrough   =   0   'False
         EndProperty
         Height          =   375
         Left            =   4680
         TabIndex        =   21
         Top             =   4320
         Width           =   975
      End
      Begin VB.TextBox txtToTalFiles 
         BackColor       =   &H00C0C0C0&
         BeginProperty Font 
            Name            =   "MS Sans Serif"
            Size            =   8.25
            Charset         =   0
            Weight          =   400
            Underline       =   0   'False
            Italic          =   0   'False
            Strikethrough   =   0   'False
         EndProperty
         Height          =   285
         Left            =   4800
         TabIndex        =   15
         Top             =   480
         Width           =   855
      End
      Begin VB.Frame Frame1 
         Caption         =   "Statistics"
         BeginProperty Font 
            Name            =   "MS Sans Serif"
            Size            =   12
            Charset         =   0
            Weight          =   400
            Underline       =   0   'False
            Italic          =   0   'False
            Strikethrough   =   0   'False
         EndProperty
         ForeColor       =   &H00FF0000&
         Height          =   2970
         Left            =   120
         TabIndex        =   1
         Top             =   930
         Width           =   5565
         Begin ComctlLib.ProgressBar ProgressBar1 
            Height          =   255
            Left            =   240
            TabIndex        =   25
            Top             =   2400
            Width           =   5055
            _ExtentX        =   8916
            _ExtentY        =   450
            _Version        =   327682
            Appearance      =   1
         End
         Begin VB.TextBox txtBytes 
            Alignment       =   1  'Right Justify
            BackColor       =   &H00C0C0C0&
            BeginProperty Font 
               Name            =   "MS Sans Serif"
               Size            =   8.25
               Charset         =   0
               Weight          =   400
               Underline       =   0   'False
               Italic          =   0   'False
               Strikethrough   =   0   'False
            EndProperty
            Height          =   285
            Left            =   780
            TabIndex        =   17
            TabStop         =   0   'False
            Top             =   1125
            Width           =   1110
         End
         Begin VB.TextBox txtToTOCCS 
            BackColor       =   &H00C0C0C0&
            BeginProperty Font 
               Name            =   "MS Sans Serif"
               Size            =   8.25
               Charset         =   0
               Weight          =   400
               Underline       =   0   'False
               Italic          =   0   'False
               Strikethrough   =   0   'False
            EndProperty
            Height          =   285
            Left            =   4290
            TabIndex        =   8
            TabStop         =   0   'False
            Top             =   1695
            Width           =   990
         End
         Begin VB.TextBox txtTotalFuncs 
            BackColor       =   &H00C0C0C0&
            BeginProperty Font 
               Name            =   "MS Sans Serif"
               Size            =   8.25
               Charset         =   0
               Weight          =   400
               Underline       =   0   'False
               Italic          =   0   'False
               Strikethrough   =   0   'False
            EndProperty
            Height          =   285
            Left            =   3225
            TabIndex        =   7
            TabStop         =   0   'False
            Top             =   1695
            Width           =   900
         End
         Begin VB.TextBox txtToTalLocs 
            BackColor       =   &H00C0C0C0&
            BeginProperty Font 
               Name            =   "MS Sans Serif"
               Size            =   8.25
               Charset         =   0
               Weight          =   400
               Underline       =   0   'False
               Italic          =   0   'False
               Strikethrough   =   0   'False
            EndProperty
            Height          =   285
            Left            =   2055
            TabIndex        =   6
            TabStop         =   0   'False
            Top             =   1695
            Width           =   990
         End
         Begin VB.TextBox txtToTbytes 
            BackColor       =   &H00C0C0C0&
            BeginProperty Font 
               Name            =   "MS Sans Serif"
               Size            =   8.25
               Charset         =   0
               Weight          =   400
               Underline       =   0   'False
               Italic          =   0   'False
               Strikethrough   =   0   'False
            EndProperty
            Height          =   285
            Left            =   765
            TabIndex        =   5
            TabStop         =   0   'False
            Top             =   1695
            Width           =   1110
         End
         Begin VB.TextBox txtCurrentOCCs 
            BackColor       =   &H00C0C0C0&
            BeginProperty Font 
               Name            =   "MS Sans Serif"
               Size            =   8.25
               Charset         =   0
               Weight          =   400
               Underline       =   0   'False
               Italic          =   0   'False
               Strikethrough   =   0   'False
            EndProperty
            Height          =   285
            Left            =   4290
            TabIndex        =   4
            TabStop         =   0   'False
            Top             =   1125
            Width           =   990
         End
         Begin VB.TextBox txtCurrentFuncs 
            BackColor       =   &H00C0C0C0&
            BeginProperty Font 
               Name            =   "MS Sans Serif"
               Size            =   8.25
               Charset         =   0
               Weight          =   400
               Underline       =   0   'False
               Italic          =   0   'False
               Strikethrough   =   0   'False
            EndProperty
            Height          =   285
            Left            =   3225
            TabIndex        =   3
            TabStop         =   0   'False
            Top             =   1125
            Width           =   900
         End
         Begin VB.TextBox txtCurrentLOCs 
            BackColor       =   &H00C0C0C0&
            BeginProperty Font 
               Name            =   "MS Sans Serif"
               Size            =   8.25
               Charset         =   0
               Weight          =   400
               Underline       =   0   'False
               Italic          =   0   'False
               Strikethrough   =   0   'False
            EndProperty
            Height          =   285
            Left            =   2055
            TabIndex        =   2
            TabStop         =   0   'False
            Top             =   1125
            Width           =   1005
         End
         Begin VB.Label Label8 
            Alignment       =   2  'Center
            Caption         =   "Total"
            BeginProperty Font 
               Name            =   "MS Sans Serif"
               Size            =   8.25
               Charset         =   0
               Weight          =   700
               Underline       =   0   'False
               Italic          =   0   'False
               Strikethrough   =   0   'False
            EndProperty
            Height          =   300
            Index           =   1
            Left            =   45
            TabIndex        =   19
            Top             =   1695
            Width           =   645
         End
         Begin VB.Label Label8 
            Alignment       =   2  'Center
            Caption         =   "Bytes"
            BeginProperty Font 
               Name            =   "MS Sans Serif"
               Size            =   8.25
               Charset         =   0
               Weight          =   700
               Underline       =   0   'False
               Italic          =   0   'False
               Strikethrough   =   0   'False
            EndProperty
            Height          =   255
            Index           =   8
            Left            =   1110
            TabIndex        =   18
            Top             =   750
            Width           =   660
         End
         Begin VB.Label Label8 
            Alignment       =   2  'Center
            Caption         =   " Date    Occs. Found"
            BeginProperty Font 
               Name            =   "MS Sans Serif"
               Size            =   8.25
               Charset         =   0
               Weight          =   700
               Underline       =   0   'False
               Italic          =   0   'False
               Strikethrough   =   0   'False
            EndProperty
            Height          =   570
            Index           =   7
            Left            =   4440
            TabIndex        =   12
            Top             =   480
            Width           =   705
         End
         Begin VB.Label Label8 
            Alignment       =   2  'Center
            Caption         =   "Current"
            BeginProperty Font 
               Name            =   "MS Sans Serif"
               Size            =   8.25
               Charset         =   0
               Weight          =   700
               Underline       =   0   'False
               Italic          =   0   'False
               Strikethrough   =   0   'False
            EndProperty
            Height          =   300
            Index           =   5
            Left            =   45
            TabIndex        =   11
            Top             =   1200
            Width           =   690
         End
         Begin VB.Label Label8 
            Alignment       =   2  'Center
            Caption         =   "Functions and Procedures"
            BeginProperty Font 
               Name            =   "MS Sans Serif"
               Size            =   8.25
               Charset         =   0
               Weight          =   700
               Underline       =   0   'False
               Italic          =   0   'False
               Strikethrough   =   0   'False
            EndProperty
            Height          =   615
            Index           =   3
            Left            =   3210
            TabIndex        =   10
            Top             =   465
            Width           =   945
         End
         Begin VB.Label Label8 
            Alignment       =   2  'Center
            Caption         =   "LOCs Processed"
            BeginProperty Font 
               Name            =   "MS Sans Serif"
               Size            =   8.25
               Charset         =   0
               Weight          =   700
               Underline       =   0   'False
               Italic          =   0   'False
               Strikethrough   =   0   'False
            EndProperty
            Height          =   435
            Index           =   2
            Left            =   2040
            TabIndex        =   9
            Top             =   585
            Width           =   930
         End
      End
      Begin VB.Label Label8 
         Alignment       =   2  'Center
         Caption         =   "Files Processed"
         BeginProperty Font 
            Name            =   "MS Sans Serif"
            Size            =   8.25
            Charset         =   0
            Weight          =   700
            Underline       =   0   'False
            Italic          =   0   'False
            Strikethrough   =   0   'False
         EndProperty
         Height          =   375
         Index           =   6
         Left            =   4680
         TabIndex        =   16
         Top             =   0
         Width           =   1095
      End
      Begin VB.Label Label8 
         Alignment       =   2  'Center
         Caption         =   "Current File"
         BeginProperty Font 
            Name            =   "MS Sans Serif"
            Size            =   8.25
            Charset         =   0
            Weight          =   700
            Underline       =   0   'False
            Italic          =   0   'False
            Strikethrough   =   0   'False
         EndProperty
         Height          =   210
         Index           =   0
         Left            =   1275
         TabIndex        =   14
         Top             =   225
         Width           =   1530
      End
      Begin VB.Label Label8 
         Alignment       =   2  'Center
         BorderStyle     =   1  'Fixed Single
         BeginProperty Font 
            Name            =   "MS Sans Serif"
            Size            =   8.25
            Charset         =   0
            Weight          =   400
            Underline       =   0   'False
            Italic          =   0   'False
            Strikethrough   =   0   'False
         EndProperty
         Height          =   255
         Index           =   4
         Left            =   120
         TabIndex        =   13
         Top             =   480
         Width           =   4485
      End
   End
   Begin VB.PictureBox CMDialog1 
      Height          =   480
      Left            =   360
      ScaleHeight     =   420
      ScaleWidth      =   1140
      TabIndex        =   20
      Top             =   840
      Width           =   1200
   End
   Begin VB.Menu mnuFile 
      Caption         =   "&File"
      Begin VB.Menu mnuInputFiles 
         Caption         =   "&Specify Input File/s"
      End
      Begin VB.Menu mnuprocess 
         Caption         =   "P&rocess Input Files"
         Begin VB.Menu mnuFast 
            Caption         =   "&Fast"
         End
         Begin VB.Menu mnuSlow 
            Caption         =   "&Slow"
         End
      End
      Begin VB.Menu mnuExit 
         Caption         =   "&Exit"
      End
   End
   Begin VB.Menu mnuHelp 
      Caption         =   "&Help"
      Begin VB.Menu mnuAbout 
         Caption         =   "&About"
      End
   End
End
Attribute VB_Name = "frmY2K1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Private Sub cmdHelp_Click()

Shell Default_Editor & " " & App.Path & "\help.txt", vbNormalFocus

End Sub


Private Sub cmdStop_Click()
    EmergencyStop = True
End Sub

Private Sub Command1_Click()

Shell Default_Editor & " " & App.Path & "\SSubs.txt", vbNormalFocus

End Sub

Private Sub Command2_Click()

Shell Default_Editor & " " & App.Path & "\SString.txt", vbNormalFocus

End Sub

Private Sub Form_Initialize()

Default_Editor = GetProfile("Default_Editor")

End Sub

Private Sub Form_Load()
    cdlgOpen.Flags = cdlOFNHideReadOnly Or cdlOFNAllowMultiselect Or cdlOFNExplorer Or _
                     cdlOFNPathMustExist Or cdlOFNFileMustExist
    cdlgOpen.Filter = "All Files (*.*)|*.*"
'    Load frmLookup
    mnuprocess.Enabled = False
End Sub



Private Sub lblSString_Click()
End Sub


Private Sub Form_Unload(Cancel As Integer)

Unload frmAbout

End Sub

Private Sub mnuFast_Click()
    Setup (0)
End Sub


Private Sub mnuInputFiles_Click()
'    frmLookup.Caption = "Files to be Scanned"
    cdlgOpen.ShowOpen
    If cdlgOpen.FileName <> "" Then
       mnuprocess.Enabled = True
       mnuInputFiles.Enabled = False
    End If
    
'    frmLookup.Visible = True
End Sub

Private Sub mnuAbout_Click()
    frmAbout.Show 1
End Sub

Private Sub mnuExit_Click()
    Unload Me
End Sub




Private Sub mnuPrintOutput_Click()

End Sub

Private Sub mnuprocess_Click()
    mnuInputFiles.Enabled = False
End Sub

Private Sub mnuSlow_Click()
    Setup (1)
End Sub


