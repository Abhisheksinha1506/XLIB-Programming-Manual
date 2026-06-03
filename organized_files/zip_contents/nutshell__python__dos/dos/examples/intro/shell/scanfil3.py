def scanner(name, function): 
    map(function, open(name, 'r').readlines())
