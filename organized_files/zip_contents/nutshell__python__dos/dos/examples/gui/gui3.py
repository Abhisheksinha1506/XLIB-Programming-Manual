from Tkinter import *
def quit():                                  # instead of 'exit' action
    print 'Hello, I must be going...'        # a custom callback handler
    import sys; sys.exit()                   # kill process (and gui box)

widget = Button(None, text='Hello event world', command=quit)
widget.pack()
widget.mainloop()
