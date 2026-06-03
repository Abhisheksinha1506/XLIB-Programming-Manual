class File:
    def __init__(self, filename):
        self.file = open(filename, 'r')     # open file; closed auto

    def __getitem__(self, i):
        line = self.file.readline()         # get next line
        if line:                            # sequential access only
            return line
        else:
            raise IndexError                # end 'for' loops, 'in'

if __name__ == '__main__':
    print "\n"  in File("filescan.py")        
    print "X\n" in File("filescan.py")      # file membership
    for line in File("filescan.py"):        # file iteration 
        print '.', line,
