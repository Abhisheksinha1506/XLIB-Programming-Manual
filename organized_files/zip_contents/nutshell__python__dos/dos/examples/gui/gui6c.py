from Tkinter import *
from gui6 import Hello

class HelloSubclass(Hello):
    def quit(self):                               # redefine quit here
        print 'hello'

    def make_widgets(self):                       # extend method here
        Hello.make_widgets(self)                  # make superclass widgets
        Button(self,                              # and add another button
               text    = 'Extend',               
               command = lambda x=self: Hello.quit(x)).pack(side=RIGHT)

if __name__ == '__main__': HelloSubclass().mainloop()
