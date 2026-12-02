import sys
input = lambda: sys.stdin.readline().rstrip()

for _ in range(int(input())):
    n = int(input())
    arr = list(map(int, input().split()))
    ans = -1e10
    add = n-1
    for i in range(n):
        ans = max(ans, arr[i]+add)
        add -= 2
    print(ans)