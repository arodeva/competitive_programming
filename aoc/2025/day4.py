from collections import deque
with open("input.txt") as f:
    grid = [line.strip() for line in f]
    grid = [[j for j in line] for line in grid]

def adj_pos(x, y):
    ans = []
    for i in range(-1, 2):
        for j in range(-1, 2):
            if i == 0 and j == 0:
                continue
            nx, ny = x + i, y + j
            if nx < 0 or nx >= len(grid) or ny < 0 or ny >= len(grid[nx]):
                continue
            ans.append((nx, ny))
    return ans

def rolls(x, y):
    ans = 0
    for (nx, ny) in adj_pos(x, y):
        if grid[nx][ny] == "@":
            ans += 1
    return ans

def valid(x, y):
    return rolls(x, y) < 4

q = deque()
for i in range(len(grid)):
    for j in range(len(grid[i])):
        if grid[i][j] == "@" and valid(i, j):
            q.append((i, j))

ans = 0
while len(q) > 0:
    x, y = q.popleft()
    if grid[x][y] != "@":
        continue
    grid[x][y] = "."
    ans += 1
    for (nx, ny) in adj_pos(x, y):
        if grid[nx][ny] == "@" and valid(nx, ny):
            q.append((nx, ny))

print(ans)
