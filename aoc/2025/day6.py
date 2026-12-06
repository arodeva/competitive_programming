with open("input.txt", "r") as f:
    data = f.read()

data_strip = [i.strip() for i in data.split("\n")]
nums, ops = data_strip[:-1], data_strip[-1]

nums = [i.split() for i in nums]
nums = [[int(x) for x in row] for row in nums]
ops = ops.split()

nums = [[nums[i][j] for i in range(len(nums))] for j in range(len(nums[0]))]

ans = 0
for op, problem in zip(ops, nums):
    cur = 0
    if op == "*":
        cur = 1
        for x in problem:
            cur *= x
    else:
        for x in problem:
            cur += x

    ans += cur

print(ans)

ans = 0
data = [i for i in data.split("\n")]
nums = data[:-1]

spl = []
for i in range(len(nums[0])):
    space = True
    for j in range(len(nums)):
        if nums[j][i] != " ":
            space = False
            break
    if space:
        spl.append(i)

aligned = []
for row in nums:
    cur = []
    last = 0
    for i in range(1, len(row)):
        if i in spl:
            cur.append(row[last:i])
            last = i + 1
    cur.append(row[last:])
    aligned.append(cur)
    # print(row)

aligned = [[aligned[i][j] for i in range(len(aligned))] for j in range(len(aligned[0]))]

ans = 0
for op, problem in zip(ops, aligned):
    nums = [0 for i in range(len(problem[0]))]
    for num in problem:
        for i, c in enumerate(num):
            if c != " ":
                nums[i] = 10 * nums[i] + int(c)

    cur = 0
    if op == "*":
        cur = 1
        for x in nums:
            cur *= x
    else:
        for x in nums:
            cur += x

    ans += cur

print(ans)

