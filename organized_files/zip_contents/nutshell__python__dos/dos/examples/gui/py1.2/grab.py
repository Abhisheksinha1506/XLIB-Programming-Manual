#!/usr/local/bin/python 
# to select window by clicking in it...

from os import system
from sys import argv
PBM = '/home/mark/stuff/pbm/pbmplus10dec91'

# grab window
print 'grabbing window...', 'Shots/'+argv[1]

# capture, show
system('xwd -frame -out Shots/%s.xwd' % argv[1])
system('xwud -in Shots/%s.xwd' % argv[1])

# to pcx (or tiff, eps)
system('%s/pnm/xwdtopnm Shots/%s.xwd > Shots/%s.ppm' % (PBM, argv[1], argv[1]))
system('%s/ppm/ppmtopcx Shots/%s.ppm > Shots/%s.pcx' % (PBM, argv[1], argv[1]))
system('rm Shots/%s.ppm' % argv[1])

