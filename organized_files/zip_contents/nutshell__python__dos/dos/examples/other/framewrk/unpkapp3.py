#!/usr/local/bin/python

################################################################
# file unpkapp3.py
# add backup of prior file contents (see unpkapp2.py)
# extend unpkapp, not app...
################################################################



from unpkapp import *


class UnpackAppBkp(UnpackApp):

    def setOutput(self, name=None):
        import os
        try:
            os.rename(name, name + '.bkp')   
        except: pass
        UnpackApp.setOutput(self, name)


if __name__ == '__main__':  UnpackAppBkp().main()

