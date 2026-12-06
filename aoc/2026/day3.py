with open("input.txt") as f:
    grid = [line.strip() for line in f]

count = 0
for size in range(2, len(grid) + 1):
    for i in range(len(grid) - size + 1):
        for j in range(len(grid[0]) - size + 1):
            if grid[i][j] == '#' and grid[i + size - 1][j] == '#' and grid[i][j + size - 1] == '#' and grid[i + size - 1][j + size - 1] == '#':
                count += 1

print(count)

# part 2
def valid(i, j):
    return i >= 0 and i < len(grid) and j >= 0 and j < len(grid[0]) and grid[i][j] == '#'

def rotated_square(i, j, size, rotation):
    x = size - rotation
    y = rotation
    good = False
    if (i == 0 and j == 1 and size == 4 and x == 3 and y == 1):
        good = True

    if not valid(i, j): return False

    j += x
    i += y
    if not valid(i, j): return False

    j -= y
    i += x 
    if not valid(i, j): return False

    j -= x
    i -= y
    if not valid(i, j): return False

    return True

total = 0
for size in range(1, len(grid) + 1):
    for i in range(len(grid)):
        for j in range(len(grid[0])):
            for rotation in range(size):
                if rotated_square(i, j, size, rotation):
                    total += 1

print(total)
