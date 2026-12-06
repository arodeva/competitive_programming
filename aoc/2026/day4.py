with open("input.txt") as f:
    barcodes = [line.strip() for line in f]

ans = 0
for line in barcodes:
    for i in range(1, len(line) + 1):
        cur = ['?' for j in range(i)]
        works = True
        for j in range(0, len(line), i):
            for k in range(min(i, len(line) - j)):
                if line[j + k] != '?' and line[j + k] != cur[k]:
                    if cur[k] == '?':
                        cur[k] = line[j + k]
                    else:
                        works = False
                        break

        if works:
            ans += i
            break

print(ans)

# part 2

ans = 0
line = "".join(barcodes)
for i in range(1, len(line) + 1):
    cur = ['?' for j in range(i)]
    works = True
    for j in range(0, len(line), i):
        for k in range(min(i, len(line) - j)):
            if line[j + k] != '?' and line[j + k] != cur[k]:
                if cur[k] == '?':
                    cur[k] = line[j + k]
                else:
                    works = False
                    break

    if works:
        ans += i
        break

print(ans)