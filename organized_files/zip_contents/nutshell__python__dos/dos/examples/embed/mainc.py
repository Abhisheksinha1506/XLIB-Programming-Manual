import main, traceback
for i in range(5):
    try:
        reload(main)
        res = main.func(4, 8)
    except: 
        print 'error'
        traceback.print_exc()
    else: print res
    if i < 4: raw_input('change main.py now...')

