import math
from collections import defaultdict, deque

with open("input.txt") as f:
    lines = [line.strip() for line in f]

# for every node, compute the min distance from each of the corner nodes
# by running bfs 4 times
# the node with the highest min distance is the middle node

n = len(lines)
adj = defaultdict(list)
for line in lines:
    u, connected = line.split("-")
    u = int(u)
    for v in connected.split(","):
        v = int(v)
        adj[u].append(v)
        adj[v].append(u)

def bfs(start):
    q = deque([start])
    dist = {start: 0}
    while len(q) > 0:
        u = q.popleft()

        for v in adj[u]:
            if v not in dist:
                dist[v] = dist[u] + 1
                q.append(v)

    return dist

min_dist = defaultdict(lambda: int(1e9))

for u, neighbors in adj.items():
    if len(neighbors) == 2:
        dist = bfs(u)

        for x, val in dist.items():
            min_dist[x] = min(min_dist[x], val)

middle = max(min_dist, key=min_dist.get)
print(middle)

# part 2
s = int(math.sqrt(len(adj)))
grid = [[0 for i in range(s)] for j in range(s)]

corners = [u for u, neighbors in adj.items() if len(neighbors) == 2]
d0 = bfs(corners[0])
c3 = next(c for c in corners if d0[c] == 2 * (s - 1))
c1, c2 = [c for c in corners if c not in (corners[0], c3)]
dist = [d0, bfs(c1), bfs(c2), bfs(c3)]

each = defaultdict(list)
for i in range(4):
    for u, x in dist[i].items():
        each[u].append(x)

manhattan = [[[0 for i in range(4)] for j in range(s)] for k in range(s)]
for i in range(s):
    for j in range(s):
        manhattan[i][j][0] = i + j
        manhattan[i][j][1] = (s - 1 - i) + j
        manhattan[i][j][2] = i + (s - 1 - j)
        manhattan[i][j][3] = (s - 1 - i) + (s - 1 - j)

for i in range(s):
    for j in range(s):
        for u, vals in each.items():
            if vals == manhattan[i][j]:
                grid[i][j] = u
                break

one = None
two = None
three = None
ans = None

for i in range(s):
    for j in range(s):
        if grid[i][j] == 1:
            one = (i, j)
        elif grid[i][j] == 2:
            two = (i, j)
        elif grid[i][j] == 3:
            three = (i, j)
        elif grid[i][j] == 2026:
            ans = (i, j)

print(one)
print(two)
print(three)
print(ans)










