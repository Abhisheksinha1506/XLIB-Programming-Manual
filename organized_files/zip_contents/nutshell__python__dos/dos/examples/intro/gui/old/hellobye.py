from Dialog  import *                   # get dialog object
from Tkinter import *                   # get Tk widgets
from hello   import Hello               # get the 'Hello' class

class HelloGoodbye(Hello):
    def really_quit(self):
        Hello.quit(self)                # do superclass quit

    def quit(self):                     # redefine quit here
        ans = Dialog(self, 
               {'title':  'Verify exit',
                'text':   "I can't let you do that, Dave. ",
                'bitmap': 'question',
                'default': 1, 'strings': ('Yes', 'No')})
        if ans.num == 0: 
            self.really_quit()

    def make_widgets(self):             # redefine make_widgets
        Hello.make_widgets(self)        # make superclass widgets
        Button(self,                    # and add some more here
               {'text':   'Goodbye',
                'command': self.really_quit,  
                 Pack:     {'side':'right'} })

if __name__ == '__main__':  HelloGoodbye().mainloop()

