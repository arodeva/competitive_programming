with open("input.txt", "r") as f:
    data = f.read()

ranges, ingredients = data.split("\n\n")

ranges = ranges.split("\n")
ranges = [tuple(map(int, s.split("-"))) for s in ranges]

ingredients = [int(i) for i in ingredients.split("\n")]

answer = 0
for i in ingredients:
    for (l, r) in ranges:
        if (l <= i <= r):
            answer += 1
            break

print(answer)

ranges.sort()
last = -1
answer = 0
for (l, r) in ranges:
    print(l, r)
    answer += max(0, r - max(l, last) + 1)
    last = max(last, r + 1)
    # print(answer)

print(answer)
