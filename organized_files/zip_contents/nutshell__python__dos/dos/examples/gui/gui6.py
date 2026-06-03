from Tkinter import *                          # get the Tk module

class Hello(Frame):                            # subclass our gui
    def __init__(self, parent=None):
        Frame.__init__(self, parent)           # do superclass init
        self.pack()
        self.make_widgets()                    # attach widgets to self

    def make_widgets(self):
        widget = Button(self, text='Hello framework world!', command=self.quit)
        widget.pack(side=LEFT)

if __name__ == '__main__': Hello().mainloop()
