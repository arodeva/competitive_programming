from shapely.geometry import Polygon
with open("input.txt", "r") as f:
    data = f.read()

data = [i.split(",") for i in data.split("\n")]
data = [[int(j) for j in pair] for pair in data]
n = len(data)

ans = 0
for i in range(n):
    for j in range(i + 1, n):
        ans = max(ans, (abs(data[i][0] - data[j][0]) + 1) * (abs(data[i][1] - data[j][1]) + 1))

print(ans)

shape = Polygon(data)
ans = 0
for i in range(n):
    for j in range(i + 1, n):
        x1, y1 = data[i]
        x2, y2 = data[j]
        # on same row or column
        if x1 == x2 or y1 == y2:
            continue
        rect = Polygon([(x1, y1), (x1, y2), (x2, y2), (x2, y1)])
        if shape.covers(rect):
            ans = max(ans, (abs(data[i][0] - data[j][0]) + 1) * (abs(data[i][1] - data[j][1]) + 1))

print(ans)
