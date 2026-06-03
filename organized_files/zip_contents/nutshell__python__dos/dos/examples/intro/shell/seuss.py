def seuss(letter, repeat):
    line = '=>'
    while 1:
        next = raw_input('Word? ')            # read from stdin
        if not next:
            break
        else:
            line = line + ' ' + next          # concatenation
    print line + (', ' + letter) * repeat     # write to stdout
