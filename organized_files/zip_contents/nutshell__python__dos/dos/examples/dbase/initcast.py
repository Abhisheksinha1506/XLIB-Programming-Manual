import shelve 
from formtest import cast
db = shelve.open('castfile')      # create a new shelve
for key in cast.keys():
    db[key] = cast[key]           # store dictionaries in shelve
