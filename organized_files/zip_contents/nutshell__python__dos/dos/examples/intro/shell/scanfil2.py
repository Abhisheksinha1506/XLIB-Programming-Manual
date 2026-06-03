def scanner(name, function): 
    file = open(name, 'r')              # create a file object
    for line in file.readlines():       # get all lines at once    
        function(line)                  # call a function object
    file.close() 
