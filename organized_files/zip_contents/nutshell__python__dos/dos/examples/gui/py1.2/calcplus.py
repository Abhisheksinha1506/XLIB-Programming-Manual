from Tkinter  import *
from calcgui1 import CalcGui

class Outer(Frame):
    def __init__(self):
        Frame.__init__(self)
        self.pack()
        Label(self, {'text':'Calc Attachment', Pack:{}} )   # side : top
        CalcGui(self)                                       # add calc frame
        Button(self, {'text':'Quit', 'command':self.quit, Pack:{}} ) 
        
Outer().mainloop()


