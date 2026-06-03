from Tkinter import *
from gui6 import Hello

class HelloSubclass(Hello):
    def quit(self):                               # redefine quit here
        print 'hello'

    def make_widgets(self):                       # redefine make_widgets
        Hello.make_widgets(self)                  # make superclass widgets
        Button(self,                              # and add some more here
               {'text':   'Extend',               # do superclass quit
                 Pack:     {'side':'right'},
                'command': lambda x=self: Hello.quit(x) }) 

if __name__ == '__main__': HelloSubclass().mainloop()
