import shelve
from formgui import FormGui       # after initcast
db = shelve.open('castfile')      # reopen shelve file
FormGui(db).mainloop()            # browse existing shelve
