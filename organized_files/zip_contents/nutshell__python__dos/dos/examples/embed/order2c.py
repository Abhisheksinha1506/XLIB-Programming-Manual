#!/usr/local/bin/python
# to test the embedded-code script, without the enclosing C app 

import order2                      # get validation function
import inventory                   # inventory, buyers
import sys, traceback              # stack dump on errors

orders = [(111, 2, 'ISpam'),       # (product, quant, buyer)
          (222, 5, 'ATest'),
          (141, 3, 'USpam'),
          (222, 1, '4More'),
          (222, 0, 'Stuff'),
          (131, 9, 'NMore')]
                                                    # no namespace or script
for order in orders: 
    print '\n', orders.index(order), order
    try:
        (warnings, errors) = apply(order2.validate, order)  
    except:
        print 'error in embedded function:', sys.exc_type, sys.exc_value
        traceback.print_exc()
        continue
    print 'errors:  ', errors   or 'none'
    print 'warnings:', warnings or 'none'
    inventory.print_files()
