import unpack3                # part-2 functions
from Tkinter import *         # widget classes

def unpackDialog():
    input = UnpackDialog().input
    print 'unpack:', input
    unpack3.unpack_file(input)    # do the non-gui file stuff

class UnpackDialog(Toplevel):
    def __init__(self):
        Toplevel.__init__(self)                   # resizable root box
        self.title('Enter Unpack Parameters')     # a label and an entry

        Label(self, text='input file?', relief=RIDGE, width=11).pack(side=LEFT)
        self.entry = Entry(self, relief=SUNKEN) 
        self.entry.pack(side=RIGHT, expand=YES, fill=X)
        self.entry.bind("<Key-Return>", self.gotit)

        self.grab_set()                   # make myself modal
        self.focus_set()
        self.wait_window()                # till I'm destroyed on return key

    def gotit(self, event):               # on return key: event.widget==Entry
        self.input = self.entry.get()     # fetch text, save in self
        self.destroy()                    # kill window, but instance lives on
    
if __name__ == "__main__":
    Button(None, text='pop', command=unpackDialog).pack()
    mainloop()
