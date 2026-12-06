from collections import deque, defaultdict

with open("input.txt", "r") as f:
    data = f.read()

data = data.split("\n")
data = [connections.split(" ") for connections in data]

adj = defaultdict(list)
for connections in data:
    device = connections[0][:-1]
    adj[device] = []
    for i in range(1, len(connections)):
        adj[device].append(connections[i])

q = deque()
q.append("you")
paths = {}
paths["you"] = 1
seen = set()

while len(q) > 0:
    u = q.popleft()
    if u in seen or u not in adj.keys():
        continue
    seen.add(u)

    for v in adj[u]:
        if v not in paths.keys():
            paths[v] = 0
        paths[v] += paths[u]
        q.append(v)

print(paths["out"])

q = deque()
q.append(("svr", False, False))
paths = defaultdict(int)
paths[("svr", False, False)] = 1
seen = set()

def topo_order():
    indeg = defaultdict(int)
    for u in adj.keys():
        indeg[u] = 0
    for u, output in adj.items():
        for v in output:
            indeg[v] += 1

    q = deque()
    for u, cnt in indeg.items():
        if cnt == 0:
            q.append(u)

    ordering = []
    while len(q) > 0:
        cur = q.popleft()
        ordering.append(cur)
        for v in adj[cur]:
            indeg[v] -= 1
            if indeg[v] == 0:
                q.append(v)

    return ordering

topo = topo_order()
dp = defaultdict(int)
dp[("svr", 0, 0)] = 1

for u in topo:
    for x in [0, 1]:
        for y in [0, 1]:
            for v in adj[u]:
                cx = x
                if v == "fft":
                    cx = 1
                cy = y
                if v == "dac":
                    cy = 1

                dp[(v, cx, cy)] += dp[(u, x, y)]

print(dp[("out", 1, 1)])


