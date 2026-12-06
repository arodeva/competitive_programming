with open("input.txt") as f:
    ranges = [line.strip() for line in f][0].split(",")


ans = 0
for rang in ranges:
    l, r = [int(x) for x in rang.split("-")]

    for i in range(l, r + 1):
        s = str(i)
        for l in range(1, len(s)):
            if len(s) % l != 0:
                continue
            pieces = [s[i*l:i*l+l] for i in range(len(s) // l)]
            if len(set(pieces)) == 1:
                ans += i
                break


print(ans)
