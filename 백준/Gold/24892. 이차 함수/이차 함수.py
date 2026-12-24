MOD = 10**9 + 7

n = int(input())
a, b = map(int, input().split())

p = (b - a)**3 * (n*n - 1)
q = 6 * n*n

print(p * pow(q, MOD - 2, MOD) % MOD)