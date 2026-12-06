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
grid = [[0 for i in range(s)] for i in range(s)]







