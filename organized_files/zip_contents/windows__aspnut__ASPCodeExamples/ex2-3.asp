<HTML>
<HEAD><TITLE>DynamicForm.asp</TITLE></HEAD>
<BODY>
Welcome to the dynamic form!
<%
' Retrieve the number of buttons the user wishes to create.
intCmdCount = Request.QueryString("button_Count")

' Insure that the sent parameter is within the acceptable
' limits.
If intCmdCount < 1 Then
	intCmdCount = 1
End If

If intCmdCount > 10 Then
	intCmdCount = 10
End If

' Create the buttons.
For intCounter = 1 to intCmdCount 
%>
	<INPUT TYPE = button VALUE = Button<%=intCounter%> 
	OnClick = "Button<%=intCounter%>_Click()">
<%	
Next
%>

<SCRIPT LANGUAGE = "VBScript">
<%
' Create the scripts for each of the created buttons.
For intCounter = 1 to intCmdCount 
%>
Sub Button<%=intCounter%>_Click()
	MsgBox "You just clicked button <%=intCounter%>."
End Sub
<%	
Next
%>
</SCRIPT>

</BODY>
</HTML>
