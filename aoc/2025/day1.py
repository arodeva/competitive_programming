with open("input.txt") as f:
    lines = [line.strip() for line in f]

cur = 50
ans = 0
for line in lines:
    direction = line[0]
    move = int(line[1:])

    if direction == 'L':
        for i in range(move):
            cur = (cur - 1) % 100
            if cur == 0:
                ans += 1
    else:
        for i in range(move):
            cur = (cur + 1) % 100
            if cur == 0:
                ans += 1

print(ans)



