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
   Begin MSComctlLib.ImageList imlColumnHeaderIcons 
      Left            =   2040
      Top             =   1320
      _ExtentX        =   1005
      _ExtentY        =   1005
      BackColor       =   -2147483643
      MaskColor       =   12632256
      _Version        =   393216
   End
   Begin MSComctlLib.ImageList imlSmallIcons 
      Left            =   2040
      Top             =   1320
      _ExtentX        =   1005
      _ExtentY        =   1005
      BackColor       =   -2147483643
      MaskColor       =   12632256
      _Version        =   393216
   End
   Begin MSComctlLib.ImageList imlIcons 
      Left            =   2040
      Top             =   1320
      _ExtentX        =   1005
      _ExtentY        =   1005
      BackColor       =   -2147483643
      MaskColor       =   12632256
      _Version        =   393216
   End
   Begin MSComctlLib.ListView lvwMain 
      Height          =   795
      Left            =   1620
      TabIndex        =   0
      Top             =   1200
      Width           =   1515
      _ExtentX        =   2672
      _ExtentY        =   1402
      LabelWrap       =   -1  'True
      HideSelection   =   -1  'True
      _Version        =   393217
      ForeColor       =   -2147483640
      BackColor       =   -2147483643
      BorderStyle     =   1
      Appearance      =   1
      NumItems        =   0
   End
   Begin VB.Menu mnuListViewTop 
      Caption         =   ""
      Visible         =   0   'False
      Begin VB.Menu mnuListView 
         Caption         =   ""
         Index           =   0
      End
   End
   Begin VB.Menu mnuListItemTop 
      Caption         =   ""
      Visible         =   0   'False
      Begin VB.Menu mnuListItem 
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
    a ListView control named lvwMain _
    an ImageList control named imlIcons _
    an ImageList control named imlSmallIcons _
    an ImageList control named imlColumnHeaderIcons
    'Create the following menus: _
        a Menu named mnuListViewTop with the Visible _
            property set to False _
        a Menu under mnuListViewTop named mnuListView _
            with the Index property set to 0 _
        a Menu named mnuListItemTop with the Visible _
            property set to False _
        a Menu under mnuListItemTop named mnuListItem _
            with the Index property set to 0

Private Sub Form_Load()
    Dim imlItem As ListImage
    
    'The following line may be necessary to locate the pictures
    'ChDir App.Path
    
    'Set up Form
    Me.Caption = "Manage Media"
    Me.Icon = LoadPicture("cd-big.ico")
    
    'Set up Menu
    Me.mnuListView(0).Caption = "&Icon View"
    Load mnuListView(1)
    Me.mnuListView(1).Caption = "&Small Icon View"
    Load mnuListView(2)
    Me.mnuListView(2).Caption = "&List View"
    Load mnuListView(3)
    Me.mnuListView(3).Caption = "&Report View"
    Me.mnuListItem(0).Caption = "&View Details"
    Load mnuListItem(1)
    Me.mnuListItem(1).Caption = "&Edit Media"
    
    'Set up ImageList for Icons
    Me.imlIcons.ImageHeight = 32
    Me.imlIcons.ImageWidth = 32
    Set imlItem = Me.imlIcons.ListImages.Add(, , LoadPicture("cd-big.ico"))
    Set imlItem = Me.imlIcons.ListImages.Add(, , LoadPicture("lp-big.ico"))
    Set imlItem = Me.imlIcons.ListImages.Add(, , LoadPicture("cass-big.ico"))
    Set imlItem = Me.imlIcons.ListImages.Add(, , LoadPicture("tape-big.ico"))
    
    'Set up ImageList for Small Icons
    Me.imlSmallIcons.ImageHeight = 16
    Me.imlSmallIcons.ImageWidth = 16
    Set imlItem = Me.imlSmallIcons.ListImages.Add(, , LoadPicture("cd-sm.ico"))
    Set imlItem = Me.imlSmallIcons.ListImages.Add(, , LoadPicture("lp-sm.ico"))
    Set imlItem = Me.imlSmallIcons.ListImages.Add(, , LoadPicture("cass-sm.ico"))
    Set imlItem = Me.imlSmallIcons.ListImages.Add(, , LoadPicture("tape-sm.ico"))
    
    'Set up ImageList for ColumnHeaders
    Me.imlColumnHeaderIcons.ImageHeight = 16
    Me.imlColumnHeaderIcons.ImageWidth = 16
    Set imlItem = Me.imlColumnHeaderIcons.ListImages.Add(, , LoadPicture("uparrow.bmp"))
    Set imlItem = Me.imlColumnHeaderIcons.ListImages.Add(, , LoadPicture("dnarrow.bmp"))
    
    'Set up ListView
    Me.lvwMain.View = lvwIcon
    Me.lvwMain.Icons = Me.imlIcons
    Me.lvwMain.SmallIcons = Me.imlSmallIcons
    Me.lvwMain.ColumnHeaderIcons = Me.imlColumnHeaderIcons
    Me.lvwMain.ColumnHeaders.Add , , "Title", 2000, lvwColumnLeft
    Me.lvwMain.ColumnHeaders.Add , , "Performer/Actor", 1500, lvwColumnLeft
    Me.lvwMain.ColumnHeaders.Add , , "Catalog #", 1000, lvwColumnLeft
    Me.lvwMain.ColumnHeaders.Add , , "Media", 1000, lvwColumnLeft
    Me.lvwMain.Arrange = lvwAutoTop
    Me.lvwMain.LabelEdit = lvwManual
    
    GetMediaRecords
End Sub

Private Sub Form_Resize()
    If Me.ScaleWidth < 1335 Or Me.ScaleHeight < 555 _
        Then Exit Sub
        
    Me.lvwMain.Move 120, 120, Me.ScaleWidth - 240, Me.ScaleHeight - 240
End Sub

Private Sub lvwMain_ColumnClick(ByVal ColumnHeader As MSComctlLib.ColumnHeader)
    Dim colVar As ColumnHeader
    
    'If the ListView is already sorted by the clicked _
        column, just reverse the order. Otherwise, sort the _
        listview by the column clicked ascending
    If Me.lvwMain.Sorted = True And ColumnHeader.SubItemIndex = Me.lvwMain.SortKey Then
        If Me.lvwMain.SortOrder = lvwAscending Then
            Me.lvwMain.SortOrder = lvwDescending
        Else
            Me.lvwMain.SortOrder = lvwAscending
        End If
    Else
        Me.lvwMain.Sorted = True
        Me.lvwMain.SortKey = ColumnHeader.SubItemIndex
        Me.lvwMain.SortOrder = lvwAscending
    End If
    
    'Now, use the sort information to update the up _
    or down arrows on the columnheader
    For Each colVar In Me.lvwMain.ColumnHeaders
        If colVar.SubItemIndex = Me.lvwMain.SortKey Then
            If Me.lvwMain.SortOrder = lvwDescending Then
                colVar.Icon = 1
            Else
                colVar.Icon = 2
            End If
        Else
            colVar.Icon = 0
        End If
    Next colVar
End Sub

Private Sub lvwMain_DblClick()
    ViewMedia Me.lvwMain.SelectedItem
End Sub

Private Sub lvwMain_MouseDown(Button As Integer, Shift As Integer, x As Single, y As Single)
    'If the mouse was clicked over an Icon, pop up the _
        ListItem menu. Otherwise, popup the ListView menu.
    If Me.lvwMain.HitTest(x, y) Is Nothing Then
        If Button = vbRightButton Then
            Me.PopupMenu mnuListViewTop
        End If
    Else
        Set Me.lvwMain.SelectedItem = Me.lvwMain.HitTest(x, y)
        If Button = vbRightButton Then
            Me.PopupMenu mnuListItemTop, , , , mnuListItem(0)
        End If
    End If
End Sub

Private Sub mnuListItem_Click(Index As Integer)
    Select Case Index
        Case 0
            ViewMedia Me.lvwMain.SelectedItem
        Case 1
            EditMedia Me.lvwMain.SelectedItem
    End Select
End Sub

Private Sub mnuListView_Click(Index As Integer)
    Select Case Index
        Case 0
            Me.lvwMain.View = lvwIcon
        Case 1
            Me.lvwMain.View = lvwSmallIcon
        Case 2
            Me.lvwMain.View = lvwList
        Case 3
            Me.lvwMain.View = lvwReport
    End Select
End Sub

Private Sub GetMediaRecords()
    Dim itmVar As ListItem
    
    'Normally, I'd get these from a database, but for _
        this sample I 'll just put these in by hand
    Set itmVar = Me.lvwMain.ListItems.Add(, , "Blizzard of Ozz", 1, 1)
    itmVar.SubItems(1) = "Ozzy Osbourne"
    itmVar.SubItems(2) = "7464-36812-2"
    itmVar.SubItems(3) = "CD"
    
    Set itmVar = Me.lvwMain.ListItems.Add(, , "Jurrasic Park", 4, 4)
    itmVar.SubItems(1) = "Sam Neil, Laura Dern, Jeff Goldblum"
    itmVar.SubItems(2) = ""
    itmVar.SubItems(3) = "Videotape"
    
    Set itmVar = Me.lvwMain.ListItems.Add(, , "Evan's Classical Favorites", 3, 3)
    itmVar.SubItems(1) = "Assorted"
    itmVar.SubItems(2) = "N/A"
    itmVar.SubItems(3) = "Cassette"
    
    Set itmVar = Me.lvwMain.ListItems.Add(, , "Tommy", 2, 2)
    itmVar.SubItems(1) = "The Who"
    itmVar.SubItems(2) = ""
    itmVar.SubItems(3) = "LP"
    
    Set itmVar = Me.lvwMain.ListItems.Add(, , "Men in Black", 4, 4)
    itmVar.SubItems(1) = "Will Smith"
    itmVar.SubItems(2) = ""
    itmVar.SubItems(3) = "Videotape"
End Sub

Private Sub EditMedia(ritmVar As ListItem)
    'Normally, there would be logic to edit the media.
    MsgBox "Editing Media: " & ritmVar.Text
End Sub

Private Sub ViewMedia(ritmVar As ListItem)
    'Normally, there would be logic to view the _
        details about the media.
    MsgBox "Viewing Media: " & ritmVar.Text
End Sub


