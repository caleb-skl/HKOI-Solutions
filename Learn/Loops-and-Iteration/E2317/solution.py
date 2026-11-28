N = int(input())
ok = True
for i in range(N):
    x = int(input())
    if x < 0 or x > 100:
        ok = False
print("All valid" if ok else "Invalid")
