import unpack3                # part-2 functions
from Tkinter import *         # widget classes

def unpackDialog():
    input = UnpackDialog().input
    print 'unpack:', input
    unpack3.unpack_file(input)    # do the boring file/text stuff...

class UnpackDialog(Toplevel):
    def __init__(self):
        Toplevel.__init__(self)          # resizable root box
        self.minsize(1,1)
        self.title('Enter Unpack Parameters')

        Label(self, {'text':'input file name?', 
                      Pack:{'side':'left'}, 'relief':'ridge', 'width':15 })
        self.entry = Entry(self, {'relief':'sunken', 
                      Pack:{'side':'right', 'expand':'yes', 'fill':'x'}})
        self.entry.bind("<Key-Return>", self.gotit)

        self.grab_set()                   # make myself modal
        self.focus_set()
        self.wait_window()                # till I'm destroyed (on return key)

    def gotit(self, event):               # on return key: event.widget==Entry
        self.input = self.entry.get()     # fetch text, save in self
        self.destroy()                    # kill window, but instance lives on
    
if __name__ == "__main__":
    b = Button(None, {'text':'pop', Pack:{}, 'command':unpackDialog})
    b.mainloop()


