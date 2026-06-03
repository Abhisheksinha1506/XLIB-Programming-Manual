import os
import environ                          # get C module's methods

def putenv(name, value):                # redefine putenv
    os.environ[name] = value            # keep os in sync
    environ.putenv(name, value)         # call C method

def getenv(name):
    value = environ.getenv(name)        # call C method
    if value != os.environ[name]:       # integrity test
        os.environ[name] = value
    return value
