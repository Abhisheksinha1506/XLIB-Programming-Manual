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
   Begin MSComctlLib.TreeView tvwMain 
      Height          =   795
      Left            =   1620
      TabIndex        =   1
      Top             =   1200
      Width           =   1515
      _ExtentX        =   2672
      _ExtentY        =   1402
      _Version        =   393217
      Style           =   7
      Appearance      =   1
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
   Begin VB.TextBox txtTotal 
      Alignment       =   1  'Right Justify
      Height          =   495
      Left            =   1740
      MultiLine       =   -1  'True
      TabIndex        =   0
      Text            =   "frmChapter5-TreeView-1.frx":0000
      Top             =   1380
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
    a TextBox named txtTotal with the MultiLine _
        property set to True and the Alignment _
        property set to vbRightJustify _
    an ImageList named imlIcons _
    a TreeView named tvwMain

Dim WithEvents lstMain As ListBox
Attribute lstMain.VB_VarHelpID = -1
Private Sub Form_Load()
    Dim imgVar As ListImage
    
    'This next line may be necessary to locate the icons
    'ChDir App.Path
    
    'We don't want the user to edit the total in _
        the TextBox
    Me.txtTotal.Locked = True
    Me.txtTotal.Text = "0.00"
    
    Set lstMain = Me.Controls.Add("vb.listbox", "lstMain", Me)
    lstMain.Visible = True
    
    'Set up ImageList for Icons
    Me.imlIcons.ImageHeight = 32
    Me.imlIcons.ImageWidth = 32
    Set imgVar = Me.imlIcons.ListImages.Add(1, "food", LoadPicture("Food.ico"))
    Set imgVar = Me.imlIcons.ListImages.Add(2, "burger", LoadPicture("Burger.ico"))
    Set imgVar = Me.imlIcons.ListImages.Add(3, "pizza", LoadPicture("Pizza.ico"))
    Set imgVar = Me.imlIcons.ListImages.Add(4, "sides", LoadPicture("Sides.ico"))
    Set imgVar = Me.imlIcons.ListImages.Add(5, "drinks", LoadPicture("Drinks.ico"))
    Set imgVar = Me.imlIcons.ListImages.Add(6, "dessert", LoadPicture("Dessert.ico"))
    
    'Set up TreeView
    Me.tvwMain.Style = tvwTreelinesPlusMinusPictureText
    
    'This is actually the default
    Me.tvwMain.ImageList = imlIcons
    
    GetFoodRecords
    
    Me.Caption = "Restaurant"
    Me.Height = 3600
    Me.Width = 5175
End Sub

Private Sub Form_Resize()
    If Me.ScaleHeight < 1000 Or Me.ScaleWidth < 1000 Then
        Exit Sub
    End If
    
    Me.tvwMain.Move 120, 120, Me.ScaleWidth * 0.6 - 180, Me.ScaleHeight - 240
    lstMain.Move Me.ScaleWidth * 0.6 + 60, 120, Me.ScaleWidth * 0.4 - 180, Me.ScaleHeight - 655
    Me.txtTotal.Move Me.ScaleWidth * 0.6 + 60, Me.ScaleHeight - 435, Me.ScaleWidth * 0.4 - 180, 315
End Sub

Private Sub tvwMain_DblClick()
    Dim sItem As String
    
    'Since the dbl-click can occur when the user wants _
        to expand a node, we have to distinguish _
        between that and double-clicking a product.
    
    If Me.tvwMain.SelectedItem.Children > 0 Then
        'This node has children, so we ignore the _
            dbl-click
        Exit Sub
    Else
        'This node doesn't have children, so we process _
            it as a sale
        sItem = Me.tvwMain.SelectedItem.Text & vbTab & Format$(Me.tvwMain.SelectedItem.Tag, "##0.00")
        lstMain.AddItem sItem
        Me.txtTotal.Text = Val(Me.txtTotal.Text) + Val(Me.tvwMain.SelectedItem.Tag)
    End If
End Sub

Private Sub GetFoodRecords()
    Dim nodItem As Node
    
    'Normally we'd get this information from a _
        database, but for this example we'll create the _
        data by hand. I'm using the Tag property of a node _
        to store the price
    Set nodItem = Me.tvwMain.Nodes.Add(, , "Top", "Select Item", "food")
    Set nodItem = Me.tvwMain.Nodes.Add("Top", tvwChild, "BurgerTop", "Burgers", "burger")
    Set nodItem = Me.tvwMain.Nodes.Add("BurgerTop", tvwChild, , "Hamburger", "burger")
    nodItem.Tag = 1.99
    Set nodItem = Me.tvwMain.Nodes.Add("BurgerTop", tvwChild, , "Double Burger", "burger")
    nodItem.Tag = 2.49
    Set nodItem = Me.tvwMain.Nodes.Add("BurgerTop", tvwChild, "TEST", "Burger Deluxe", "burger")
    nodItem.Tag = 2.99
    Set nodItem = Me.tvwMain.Nodes.Add("Top", tvwChild, "PizzaTop", "Pizza", "pizza")
    Set nodItem = Me.tvwMain.Nodes.Add("PizzaTop", tvwChild, , "Personal Pizza", "pizza")
    nodItem.Tag = 2.49
    Set nodItem = Me.tvwMain.Nodes.Add("PizzaTop", tvwChild, , "10 Inch Pizza", "pizza")
    nodItem.Tag = 5.49
    Set nodItem = Me.tvwMain.Nodes.Add("PizzaTop", tvwChild, , "12 Inch Pizza", "pizza")
    nodItem.Tag = 7.49
    Set nodItem = Me.tvwMain.Nodes.Add("PizzaTop", tvwChild, , "Super Family Pizza", "pizza")
    nodItem.Tag = 9.99
    Set nodItem = Me.tvwMain.Nodes.Add("Top", tvwChild, "SidesTop", "Sides", "sides")
    Set nodItem = Me.tvwMain.Nodes.Add("SidesTop", tvwChild, , "Small Fries", "sides")
    nodItem.Tag = 0.99
    Set nodItem = Me.tvwMain.Nodes.Add("SidesTop", tvwChild, , "Large Fries", "sides")
    nodItem.Tag = 1.39
    Set nodItem = Me.tvwMain.Nodes.Add("SidesTop", tvwChild, , "Garlic Bread", "sides")
    nodItem.Tag = 0.99
    Set nodItem = Me.tvwMain.Nodes.Add("SidesTop", tvwChild, , "Side Salad", "sides")
    nodItem.Tag = 0.99
    Set nodItem = Me.tvwMain.Nodes.Add("Top", tvwChild, "DrinksTop", "Drinks", "drinks")
    Set nodItem = Me.tvwMain.Nodes.Add("DrinksTop", tvwChild, , "Cola Soda", "drinks")
    nodItem.Tag = 1.09
    Set nodItem = Me.tvwMain.Nodes.Add("DrinksTop", tvwChild, , "Diet Cola Soda", "drinks")
    nodItem.Tag = 1.09
    Set nodItem = Me.tvwMain.Nodes.Add("DrinksTop", tvwChild, , "Lemon/Lime Soda", "drinks")
    nodItem.Tag = 1.09
    Set nodItem = Me.tvwMain.Nodes.Add("DrinksTop", tvwChild, , "Domestic Beer", "drinks")
    nodItem.Tag = 2.49
    Set nodItem = Me.tvwMain.Nodes.Add("DrinksTop", tvwChild, , "Red/White Wine", "drinks")
    nodItem.Tag = 2.99
    Set nodItem = Me.tvwMain.Nodes.Add("Top", tvwChild, "DessertTop", "Dessert", "dessert")
    Set nodItem = Me.tvwMain.Nodes.Add("DessertTop", tvwChild, , "Apple Pie Slice", "dessert")
    nodItem.Tag = 2.49
    Set nodItem = Me.tvwMain.Nodes.Add("DessertTop", tvwChild, , "Cheesecake Slice", "dessert")
    nodItem.Tag = 2.49
    Set nodItem = Me.tvwMain.Nodes.Add("DessertTop", tvwChild, , "Ice Cream Cone", "dessert")
    nodItem.Tag = 1.49
    Set nodItem = Me.tvwMain.Nodes.Add("DessertTop", tvwChild, , "Hot Fudge Sundae", "dessert")
    nodItem.Tag = 2.99
    Set nodItem = Me.tvwMain.Nodes.Add("DessertTop", tvwChild, , "Asst Fruit Cup", "dessert")
    nodItem.Tag = 0.99
    
    'Expand the top level node
    Me.tvwMain.Nodes("Top").Expanded = True
End Sub
