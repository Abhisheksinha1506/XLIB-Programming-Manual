def ftest(obj, val):
    obj.set(val)
    print obj.get()

class Ctest:
    def set(self, x):  self.x = x
    def get(self):     return self.x

def doit():
    inst = Ctest()
    ftest(inst, 99)
