with open("input.txt") as f:
    lines = [line.strip() for line in f]

nums = [int(i) for i in lines]

freq = {}

for i in nums:
    freq[i] = freq.get(i, 0) + 1

freq = sorted(freq.items(), key = lambda item: -item[1])

ans = freq[0][0] * freq[1][0] * freq[2][0]
print(ans)

ans = freq[-1][0] * freq[-2][0] * freq[-3][0]
print(ans)


