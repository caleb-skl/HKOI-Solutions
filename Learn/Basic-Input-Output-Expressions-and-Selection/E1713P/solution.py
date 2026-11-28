A = int(input())
B = int(input())
s = A + B
if s % 2 == 0:
    print(s // 2)
else:
    print(f"{s / 2:.1f}")
