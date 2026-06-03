import set

def doit(Class, rep):
    a = Class(range(50))                 # a 50-integer set
    b = Class(range(20))                 # a 20-integer set
    c = Class(range(10))
    d = Class(range(5))
    for i in range(5):
        t = a & b & c & d                # 3 intersections
        t = a | b | c | d

if __name__ == '__main__': 
    import timer, sys
    print 'start...'
    print timer.test(eval(sys.argv[1]), lambda i: doit(set.Set, i))
