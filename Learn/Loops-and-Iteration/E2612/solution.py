N = int(input())
if N == 1:
    print("Neither")
else:
    prime = True
    d = 2
    while d * d <= N:
        if N % d == 0:
            prime = False
            break
        d += 1
    print("Prime" if prime else "Composite")
