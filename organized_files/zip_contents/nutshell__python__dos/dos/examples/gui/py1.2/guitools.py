from Tkinter import *

def frame(root, side): 
    return Frame(root, {Pack:{'side':side, 'expand':'yes', 'fill':'both'}})

def label(root, side, text):
    return Label(root, {'text':text, 'relief':'ridge', 
                         Pack:{'side':side, 'expand':'yes', 'fill':'both'}})

def button(root, side, text, command): 
    return Button(root, {'text':text, 'command':command, 
                          Pack:{'side':side, 'expand':'yes', 'fill':'both'}})

def entry(root, side, linkvar):
    return Entry(root, {'relief':'sunken', 'textvariable':linkvar,
                         Pack:{'side':side, 'expand':'yes', 'fill':'both'}})
