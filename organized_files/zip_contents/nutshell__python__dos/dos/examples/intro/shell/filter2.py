def filter(function):
    import sys                            # no explicit files
    while 1:                              # use stdio streams
        line = sys.stdin.readline()       # or raw_input()
        if not line: break
        print function(line),             # or sys.stdout.write()
