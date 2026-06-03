from Tkinter import *                   # get the Tk module

class Hello(Frame):                     # subclass our GUI
     def __init__(self, master=None):   # constructor method
         Frame.__init__(self, master)
         self.pack()
         self.make_widgets()

     def make_widgets(self):            # attach a button to 'me'
         Button(self, 
               {'text':   'Hello world',
                'command': self.quit,  
                 Pack:     {'side':'left'} })

if __name__ == '__main__':  Hello().mainloop()
