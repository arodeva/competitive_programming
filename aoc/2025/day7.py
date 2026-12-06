from collections import deque

with open("input.txt", "r") as f:
    data = f.read()

grid = [[i for i in s] for s in data.split("\n")]
n, m = len(grid), len(grid[0])

sx, sy = -1, -1
for i in range(n):
    for j in range(m):
        if grid[i][j] == 'S':
            sx, sy = i, j

q = deque()
q.append((sx, sy))
visited = [[False for j in range(m)] for i in range(n)]

ans = 0
while len(q):
    x, y = q.popleft()
    if visited[x][y]:
        continue
    visited[x][y] = True

    if grid[x][y] == '^':
        ans += 1
        q.append((x, y - 1))
        q.append((x, y + 1))
    elif x + 1 < n:
        q.append((x + 1, y))

print(ans)

dp = [[0 for j in range(m)] for i in range(n)]
dp[sx][sy] = 1

for i in range(n - 1):
    for j in range(m):
        if grid[i][j] == '^':
            dp[i][j + 1] += dp[i][j]
            dp[i][j - 1] += dp[i][j]
            dp[i][j] = 0
    for j in range(m):
        dp[i + 1][j] += dp[i][j]

# for i in dp:
#     print(i)

ans = 0
for i in dp[-1]:
    ans += i

print(ans)







