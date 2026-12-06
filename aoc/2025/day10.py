import numpy as np
import cvxpy as cp

with open("input.txt", "r") as f:
    data = f.read()

data = data.split("\n")
total = 0
for machine in data:
    machine = machine.split(" ")
    lights, buttons = machine[0], machine[1:-1]

    lights = lights[1:-1]
    lights = [i == '#' for i in lights]

    buttons = [[int(j) for j in i[1:-1].split(",")] for i in buttons]
    n = len(buttons)
    ans = n + 1

    for i in range(1 << n):
        on = [False for i in range(len(lights))]
        for j in range(n):
            if (i & (1 << j)):
                for x in buttons[j]:
                    on[x] = not on[x]
        if on == lights:
            ans = min(ans, i.bit_count())

    total += ans

print(total)

total = 0
for machine in data:
    machine = machine.split(" ")
    lights, buttons, joltage = machine[0], machine[1:-1], machine[-1]

    lights = lights[1:-1]
    lights = [i == '#' for i in lights]

    buttons = [[int(j) for j in i[1:-1].split(",")] for i in buttons]
    n = len(buttons)

    joltage = [int(i) for i in joltage[1:-1].split(",")]
    prod = 0
    for i in joltage:
        prod = max(prod, i)

    m = len(joltage)
    A = np.zeros((m, n))
    for i, button in enumerate(buttons):
        for j in button:
            A[j][i] = 1

    b = np.array(joltage)

    x = cp.Variable(n, integer=True)

    constraints = [A @ x == b, x >= 0]
    objective = cp.Minimize(cp.sum(x))

    prob = cp.Problem(objective, constraints)
    prob.solve(solver=cp.CBC)

    total += int(x.value.sum())


print(total)




