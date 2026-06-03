#!/usr/local/bin/python
from formgui  import FormGui
from formtbl2 import *
from person   import Person
FormGui(ClassTable(Person, ShelveTable(None,'folks'))).mainloop()
