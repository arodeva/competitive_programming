with open("input.txt") as f:
    program = f.readline().strip()

order = "roygbv"
pos = {order[i]: i for i in range(len(order))}

def calculate(seq):
    cur = 0
    for char in seq:
        next = pos[char]
        if next <= cur % 6:
            cur += next + (6 - cur % 6)
        else:
            cur += next - cur % 6
    return cur

print(calculate(program))

count = {i: 0 for i in pos.keys()}

for i in program:
    count[i] += 1

cur = 0
ans = ""
for i in range(len(program)):
    for j in range(len(order)):
        idx = (cur - j + 6) % 6
        if count[order[idx]] > 0:
            ans += order[idx]
            cur = idx
            count[order[idx]] -= 1
            break

print(calculate(ans))
