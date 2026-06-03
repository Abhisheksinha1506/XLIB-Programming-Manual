from Tkinter import *
 
def greeting():
    print 'Hello stdio world!...'

win = Frame()	
win.pack()
Label(win,  {'text': 'Hello container world',      Pack: {'side': 'top'} })
Button(win, {'text': 'Hello', 'command': greeting, Pack: {'side': 'left'} })
Button(win, {'text': 'Quit',  'command': win.quit, Pack: {'side': 'right'} })
 
win.mainloop()

