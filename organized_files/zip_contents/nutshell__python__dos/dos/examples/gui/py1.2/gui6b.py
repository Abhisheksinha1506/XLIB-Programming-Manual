from Tkinter import *                    # get widget classes
from gui6 import Hello                   # get a subframe class
 
parent = Frame(None, {Pack:{}})          # make a container widget
Hello(parent, {Pack:{'side':'right'}})   # attach Hello instead of running it

Button(parent, {'text':'Attach', Pack:{'side':'left'}, 'command':'exit'})
parent.mainloop()
