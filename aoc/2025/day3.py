with open("input.txt") as f:
    banks = [line.strip() for line in f]

ans = 0
for bank in banks:
    dp = [-1 for i in range(13)]
    dp[0] = 0
    for i in range(len(bank)):
        dig = int(bank[i])
        for j in range(12, 0, -1):
            if dp[j - 1] != -1:
                dp[j] = max(dp[j], 10 * dp[j - 1] + dig)
    ans += dp[12]

print(ans)