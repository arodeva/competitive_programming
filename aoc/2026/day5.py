def append(cur, val):
    return cur * 10 + val

def multiply(cur, val):
    return cur * val

def divide(cur, val):
    return cur // val

def replace(cur, a, b):
    return int(str(cur).replace(str(a), str(b)))

def oct(cur):
    return int(format(cur, 'o'))

def bksp(cur):
    return cur // 10

funcs = [oct, bksp, lambda x : append(x, 6), lambda x : multiply(x, 9), 
lambda x : replace(x, 1, 9), lambda x : divide(x, 3), lambda x : multiply(x, 7), lambda x : replace(x, 0, 9), lambda x : append(x, 3)]

practice_funcs = [lambda x : append(x, 9), lambda x : multiply(x, 9), lambda x : divide(x, 2), lambda x : replace(x, 1, 9), oct, bksp]

vals = {0}
for _ in range(3):
    new_vals = vals.copy()
    for i in vals:
        for func in funcs:
            new_vals.add(func(i))
    vals = new_vals

print(sum(vals))

# part 2
import sys

sys.setrecursionlimit(10000)

seen = set()
def dfs(cur):
    seen.add(cur)
    for func in funcs:
        output = func(cur)
        if output > 9999 or output in seen: continue

        dfs(output)

dfs(0)
print(sum(seen))