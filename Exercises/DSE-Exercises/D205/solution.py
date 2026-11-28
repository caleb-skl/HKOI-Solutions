N = int(input())
n = N
factors = []
d = 2
while d * d <= n:
    while n % d == 0:
        factors.append(str(d))
        n //= d
    d += 1
if n > 1:
    factors.append(str(n))
print(str(N) + "=" + "*".join(factors))
