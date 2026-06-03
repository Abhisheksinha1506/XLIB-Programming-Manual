def filter(name, function):               # filter file through function
    input  = open(name, 'r')              # create file objects
    output = open(name + '.out', 'w')     # explicit output file too
    for line in input.readlines():
        output.write(function(line))      # write the modified line
    input.close() 
    output.close()                        # output has a '.out' suffix
