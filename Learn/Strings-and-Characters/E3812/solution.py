parts = input().split()
A = int(parts[0])
op = parts[1]
B = int(parts[2])
if op == '+':
    print(A + B)
elif op == '-':
    print(A - B)
else:
    print(A * B)
