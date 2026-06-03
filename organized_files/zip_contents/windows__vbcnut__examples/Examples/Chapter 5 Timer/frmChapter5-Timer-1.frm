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
End
Attribute VB_Name = "Form1"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = False
Attribute VB_PredeclaredId = True
Attribute VB_Exposed = False
Option Explicit

Dim iMinutes As Integer
Dim WithEvents tmrMain As Timer
Attribute tmrMain.VB_VarHelpID = -1

Private Sub Form_Load()
    Set tmrMain = Me.Controls.Add("vb.timer", "tmrMain", Me)
    'Set the actual Timer control to 60 seconds
    tmrMain.Interval = 60000
End Sub

Private Sub tmrMain_Timer()
    'Increase the Minute counter by 1
    iMinutes = iMinutes + 1
    
    'Check to see if 5 minutes have elapsed
    If iMinutes = 5 Then
        'Stop the timer since it will stop during the Message Box _
            anyway
        tmrMain.Enabled = False
        
        MsgBox "5 Minutes!"
        
        'Reset the Minute counter back to 0
        iMinutes = 0
        
        'Turn the Timer back on
        tmrMain.Enabled = True
    End If
End Sub
