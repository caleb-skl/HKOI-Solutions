n = int(input())
p = int(input())
prime = [True] * (n + 1)
prime[0] = False
prime[1] = False
for m in range(2 * p, n + 1, p):
    prime[m] = False
for i in range(n + 1):
    print(int(prime[i]), end='')
print()
