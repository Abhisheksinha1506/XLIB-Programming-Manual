#!/usr/local/bin/python
import os, glob
for x in glob.glob('*.py'):
    print x
    os.system("mail stuff@psa.org -s %s < %s" % (x, x))
