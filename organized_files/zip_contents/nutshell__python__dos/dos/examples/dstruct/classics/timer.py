def test(expr, reps):                                                           
    import time
    start = time.time()                                                   
    for i in range(reps):  
        x = expr()                 # call it 'reps' times                                 
    return time.time() - start                                          
