S = input()
Q = int(input())
cur = S
for _ in range(Q):
    A, B = input().split()
    cur = ''.join(B if ch == A else (A if ch == B else ch) for ch in cur)
    print(cur)
