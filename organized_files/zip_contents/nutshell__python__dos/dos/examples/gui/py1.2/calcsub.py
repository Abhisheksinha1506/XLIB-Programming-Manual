from Tkinter  import *
from calcgui1 import CalcGui

class Inner(CalcGui):
    def __init__(self):
        CalcGui.__init__(self)
        Label(self, {'text':'Calc Subclass', Pack:{}} )
        Button(self, {'text':'Quit', 'command':self.quit, Pack:{}} ) 
        
Inner().mainloop()
