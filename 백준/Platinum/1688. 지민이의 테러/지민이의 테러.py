import sys
# sys.stdin = open("input.txt", "r", encoding="utf-8")
input = lambda: sys.stdin.readline().rstrip()


class Vector:
    def __init__(self, x, y):
        self.x = x
        self.y = y
    def __sub__(self, v):
        return Vector(self.x - v.x, self.y - v.y)
    def __isub__(self, v):
        return self - v

def ccw(v1, v2, v3):
    v1 -= v3
    v2 -= v3
    cp = v1.x * v2.y - v1.y * v2.x
    if cp == 0: return 0
    return 1 if cp > 0 else -1

def point_seg(p, a, b):
    return (
        ccw(a, b, p) == 0
        and min(a.x, b.x) <= p.x <= max(a.x, b.x)
        and min(a.y, b.y) <= p.y <= max(a.y, b.y)
    )

def seg_seg(a, b, c, d):
    ab = ccw(a, b, c) * ccw(a, b, d)
    cd = ccw(c, d, a) * ccw(c, d, b)
    if ab == 0 and cd == 0:
        return (
            max(min(a.x, b.x), min(c.x, d.x))
            <= min(max(a.x, b.x), max(c.x, d.x))
            and
            max(min(a.y, b.y), min(c.y, d.y))
            <= min(max(a.y, b.y), max(c.y, d.y))
        )
    return ab <= 0 and cd <= 0

def solve(arr, p):
    p3 = Vector(10**10, p.y+1)
    border = False
    cnt = 0
    for i in range(n):
        p1 = arr[i]
        p2 = arr[0] if i==n-1 else arr[i+1]
        if point_seg(p, p1, p2):
            border = True
            break
        if seg_seg(p1, p2, p3, p):
            cnt += 1
    if border or (cnt&1):
        return True
    return False
            

n = int(input())
arr = [Vector(*map(int, input().split())) for _ in range(n)]

for _ in range(3):
    print(int(solve(arr, Vector(*map(int, input().split())))))
