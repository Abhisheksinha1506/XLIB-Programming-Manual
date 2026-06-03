#!/usr/local/bin/python
from timer import test                  # second counter (time.time)
import stack1, stack2, faststack        # python stacks: module, classes 
import stackmod, stacktype              # c extension stacks: module, type

from sys import argv
from string import atoi                     # versus eval()
rep, pushes, pops, items = 50, 50, 50, 50   # defaults
try:
    [rep, pushes, pops, items] = map(atoi, argv[1:])
except: pass
print rep, pushes, pops, items

def doit_module(mod):
    for i in range(pushes): mod.push('hello')    # strings only for C
    for i in range(items):  t = mod.item(i)
    for i in range(pops):   mod.pop()

def doit_object(Maker):                          # type has no init args
    x = Maker()                                  # type or class instance
    for i in range(pushes): x.push('hello')      # strings only for C
    for i in range(items):  t = x[i]
    for i in range(pops):   x.pop()

# test modules: python/c
print "Python module:", test(rep, lambda i: doit_module(stack1))
print "C ext module: ", test(rep, lambda i: doit_module(stackmod)), '\n'

# test objects: class/type
print "Python Stack:    ", test(rep, lambda i: doit_object(stack2.Stack))  
print "Python FastStack:", test(rep, lambda i: doit_object(faststack.FastStack))
print "C Stack exttype: ", test(rep, lambda i: doit_object(stacktype.Stack))    
