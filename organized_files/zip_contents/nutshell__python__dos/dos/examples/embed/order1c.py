#!/usr/local/bin/python
# to test the embedded-code script, without the enclosing C app 

import inventory                   # inventory, buyers
import sys, traceback              # stack dump on errors

orders = [(111, 2, 'ISpam'),       # (product, quant, buyer)
          (222, 5, 'ATest'),
          (141, 3, 'USpam'),
          (222, 1, '4More'),
          (222, 0, 'Stuff'),
          (131, 9, 'NMore')]

names  = {}                                # namespace dict
script = open('order1.py', 'r').read()     # load code-string
for order in orders:
    print '\n', orders.index(order), order
    names['PRODUCT'], names['QUANTITY'], names['BUYER'] = order
    try:
        exec script in names, names
    except:
        print 'error in embedded code:', sys.exc_type, sys.exc_value
        traceback.print_exc()
        continue
    print 'errors:  ', names['ERRORS']   or 'none'
    print 'warnings:', names['WARNINGS'] or 'none'
    inventory.print_files()
