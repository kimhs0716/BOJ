MOD = 998244353
N = int(input())
if N % 4 == 1:
    k = (N - 1) // 4
    ans = (1 - pow(3, -k, MOD)) % MOD
else:
    ans = 1
print(ans)