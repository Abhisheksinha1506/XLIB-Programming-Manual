def test(reps, func):                                                           
    import time
    start = time.time()            # current seconds
    for i in xrange(reps):  
        x = func(i)                # call it 'reps' times                                 
    return time.time() - start     # stop - start time                                     
