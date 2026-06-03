class OperandButton(Button):
    def __init__(self, parent, text, char):
        self.text = text
        self.char = char
        Button.__init__(self, parent, 
                           {'text':    char,
                            'command': self.press,
                             Pack: {'side':'left', 'expand':1, 'fill':'both'}})
    def press(self):
        self.text.set( self.text.get() + self.char )     # show my char

...
for char in row: OperandButton(frm, text, char)   # in CalcGui   


