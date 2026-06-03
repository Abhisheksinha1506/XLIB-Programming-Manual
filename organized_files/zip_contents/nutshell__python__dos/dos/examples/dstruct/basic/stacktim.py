#!/usr/local/bin/python
import stack2           # list-based stacks: [x]+y
import faststack        # tuple-tree stacks: (x,y)
from timer import test

from sys import argv
pushes, pops, items = eval(argv[1]), eval(argv[2]), eval(argv[3])

def doit(stack_class, rep):
    x = stack_class('spam')
    for i in range(pushes): x.push(i)
    for i in range(items):  t = x[i]
    for i in range(pops):   x.pop()
    #print rep, x[0], len(x)

print test(20, lambda i: doit(stack2.Stack, i))         # test Stacks
print test(20, lambda i: doit(faststack.FastStack, i))  # test FastStacks
