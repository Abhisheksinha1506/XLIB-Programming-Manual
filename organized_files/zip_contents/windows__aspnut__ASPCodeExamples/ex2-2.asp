<HTML>
<HEAD><TITLE>Example</TITLE></HEAD>
<BODY>
<%
' Construct a greeting string with a salutation and the
' the current time on the server (retrieved from the TimeNow()
' function) and then display that in the HTML sent to the
' client.
strGreetingMsg = "Hello. It is now " & Time() & _
                 " on the server."
Response.Write strGreetingMsg
%>
</BODY>
</HTML>
