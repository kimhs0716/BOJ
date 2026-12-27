total = 0

for _ in range(12):
    a, b = input().strip().split('.')
    total += int(a) * 100 + int(b.ljust(2, '0'))

q, r = divmod(total, 12)
if r * 2 >= 12:
    q += 1

print(f'${q // 100}.{q % 100:02d}')