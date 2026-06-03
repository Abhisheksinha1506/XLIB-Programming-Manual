from Dialog  import *                   # get dialog object
from Tkinter import *                   # get Tk widgets
from hello   import Hello               # get the 'Hello' class

class HelloGoodbye(Hello):
    def really_quit(self):
        Hello.quit(self)                # do superclass quit

    def quit(self):                     # redefine quit here
        ans = Dialog(self, 
                 title   = 'Verify exit',
                 text    = "I can't let you do that, Dave.",
                 bitmap  = 'question',
                 strings = ('Yes', 'No'), default = 1)
        if ans.num == 0: 
            self.really_quit()

    def make_widgets(self):             # extend superclass method
        Hello.make_widgets(self) 
        extra = Button(self, text='Goodbye', command=self.really_quit)
        extra.pack(side=RIGHT)

if __name__ == '__main__':  HelloGoodbye().mainloop()

