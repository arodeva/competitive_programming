with open("input.txt", "r") as f:
    data = f.read()

data = [i.split(",") for i in data.split("\n")]
data = [[int(j) for j in i] for i in data]
n = len(data)

dist = []
for i in range(n):
    x = data[i]
    for j in range(i + 1, n):
        y = data[j]
        d = (x[0] - y[0]) ** 2 + (x[1] - y[1]) ** 2 + (x[2] - y[2]) ** 2
        dist.append((d, i, j))

dist.sort()

circuit = [i for i in range(n)]
cur = 0
for (d, i, j) in dist:
    if cur >= 1000:
        break

    cur += 1
    if circuit[i] == circuit[j]:
        continue
    val = circuit[j]

    for k in range(n):
        if circuit[k] == val:
            circuit[k] = circuit[i]
    # print("circuits: ", len(set(circuit)))

cnt = [0 for i in range(n)]
for i in circuit:
    cnt[i] += 1

cnt.sort()
ans = cnt[-1] * cnt[-2] * cnt[-3]

print(ans)

circuit = [i for i in range(n)]
num = n
for (d, i, j) in dist:
    if circuit[i] == circuit[j]:
        continue
    num -= 1
    if num == 1:
        print(data[i][0] * data[j][0])
        break
    val = circuit[j]

    for k in range(n):
        if circuit[k] == val:
            circuit[k] = circuit[i]
    # print("circuits: ", len(set(circuit)))
