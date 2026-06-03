#!/usr/local/bin/python

#########################################
# % unpkapp.py -i packed1 -v
# app.appRun('unpkapp.py', args...)
# app.appCall(UnpackApp, args...)
#########################################

import string
from apptools import StreamApp
from textpack import marker

class UnpackApp(StreamApp):
    def start(self):
        self.endargs()          # ignore more -o's, etc.

    def run(self):
        mlen = len(marker)
        while 1:
            line = self.readline()
            if not line: 
                break
            elif line[:mlen] != marker:
                self.write(line)
            else:
                name = string.strip(line[mlen:])
                self.message('creating: ' + name)
                self.setOutput(name)

if __name__ == '__main__':  UnpackApp().main()

