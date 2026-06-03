def sort(list, func = lambda x,y: x <= y):		
    res = list[:0]
    for j in range(len(list)):
        i = 0
        for y in res:
            if func(list[j], y): break
            i = i+1
        res = res[:i] + list[j:j+1] + res[i:]
    return res 

if __name__ == '__main__':
    table = ( {'name':'doe'}, {'name':'john'} )
    print sort(table, lambda x, y: x['name'] > y['name'])
    print sort(table, lambda x, y: x['name'] <= y['name'])
