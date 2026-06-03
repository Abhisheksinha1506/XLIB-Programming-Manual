VERSION 5.00
Object = "{38911DA0-E448-11D0-84A3-00DD01104159}#1.1#0"; "COMCT332.OCX"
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
   Begin MSComctlLib.ImageList imlMain 
      Index           =   0
      Left            =   2040
      Top             =   1320
      _ExtentX        =   1005
      _ExtentY        =   1005
      BackColor       =   -2147483643
      MaskColor       =   12632256
      _Version        =   393216
   End
   Begin MSComctlLib.Toolbar tbrMain 
      Align           =   1  'Align Top
      Height          =   630
      Index           =   0
      Left            =   0
      TabIndex        =   1
      Top             =   0
      Width           =   4680
      _ExtentX        =   8255
      _ExtentY        =   1111
      ButtonWidth     =   609
      ButtonHeight    =   953
      Appearance      =   1
      _Version        =   393216
   End
   Begin ComCtl3.CoolBar cbrMain 
      Height          =   810
      Left            =   540
      TabIndex        =   0
      Top             =   1080
      Width           =   3615
      _ExtentX        =   6376
      _ExtentY        =   1429
      _CBWidth        =   3615
      _CBHeight       =   810
      _Version        =   "6.0.8169"
      MinHeight1      =   360
      Width1          =   2880
      NewRow1         =   0   'False
      MinHeight2      =   360
      Width2          =   1440
      NewRow2         =   -1  'True
      MinHeight3      =   360
      Width3          =   1440
      NewRow3         =   0   'False
   End
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit
'For this example, create the following controls: _
    a CoolBar control named cbrMain _
    a Toolbar control named tbrMain _
        with its Index property set to 0 _
    an ImageList control named imlMain _
        with its Index property set to 0

Private Sub Form_Load()
    Dim btnVar As Button
    Dim lsiVar As ListImage
    
    'The following line may help to locate the bitmaps
    'ChDir App.Path
    
    Load Me.tbrMain(1)
    Set lsiVar = Me.imlMain(0).ListImages.Add(1, , LoadPicture("New.bmp"))
    Set lsiVar = Me.imlMain(0).ListImages.Add(2, , LoadPicture("Open.bmp"))
    Set lsiVar = Me.imlMain(0).ListImages.Add(3, , LoadPicture("Save.bmp"))
    Set lsiVar = Me.imlMain(0).ListImages.Add(4, , LoadPicture("Print.bmp"))
    Set lsiVar = Me.imlMain(0).ListImages.Add(5, , LoadPicture("Cut.bmp"))
    Set lsiVar = Me.imlMain(0).ListImages.Add(6, , LoadPicture("Copy.bmp"))
    Set lsiVar = Me.imlMain(0).ListImages.Add(7, , LoadPicture("Paste.bmp"))
    Set lsiVar = Me.imlMain(0).ListImages.Add(8, , LoadPicture("Delete.bmp"))
    
    Me.tbrMain(0).Align = vbAlignTop
    Me.tbrMain(0).Appearance = ccFlat
    Me.tbrMain(0).BorderStyle = ccNone
    Me.tbrMain(0).Style = tbrFlat
    
    Set Me.tbrMain(0).ImageList = Me.imlMain(0)
    
    Set btnVar = Me.tbrMain(0).Buttons.Add(1, , , , 1)
    btnVar.ToolTipText = "New"
    
    Set btnVar = Me.tbrMain(0).Buttons.Add(2, , , , 2)
    btnVar.ToolTipText = "Open"
    
    Set btnVar = Me.tbrMain(0).Buttons.Add(3, , , , 3)
    btnVar.ToolTipText = "Save"
    
    Set btnVar = Me.tbrMain(0).Buttons.Add(4, , , , 4)
    btnVar.ToolTipText = "Print"
    
    Me.tbrMain(1).Align = vbAlignTop
    Me.tbrMain(1).Appearance = ccFlat
    Me.tbrMain(1).BorderStyle = ccNone
    Me.tbrMain(1).Style = tbrFlat
    
    Set Me.tbrMain(1).ImageList = Me.imlMain(0)
    
    Set btnVar = Me.tbrMain(1).Buttons.Add(1, , , , 5)
    btnVar.ToolTipText = "Cut"
    
    Set btnVar = Me.tbrMain(1).Buttons.Add(2, , , , 6)
    btnVar.ToolTipText = "Copy"
    
    Set btnVar = Me.tbrMain(1).Buttons.Add(3, , , , 7)
    btnVar.ToolTipText = "Paste"
    
    Set btnVar = Me.tbrMain(1).Buttons.Add(4, , , , 8)
    btnVar.ToolTipText = "Delete"
        
    'The following DoEvents command allows the above _
        changes to take place before moving on to the _
        upcoming changes.
    DoEvents
    
    Do While Me.cbrMain.Bands.Count > 2
        Me.cbrMain.Bands.Remove Me.cbrMain.Bands.Count
    Loop
    
    Me.cbrMain.Align = vbAlignTop
    Me.cbrMain.Bands(1).Caption = "File"
    Me.cbrMain.Bands(2).Caption = "Edit"
    
    Set Me.tbrMain(0).Container = Me.cbrMain
    Set Me.tbrMain(1).Container = Me.cbrMain
    Set Me.cbrMain.Bands(1).Child = Me.tbrMain(0)
    Set Me.cbrMain.Bands(2).Child = Me.tbrMain(1)
End Sub

