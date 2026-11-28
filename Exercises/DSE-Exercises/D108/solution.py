a = float(input())
op = input().strip()
b = float(input())
if op == "+":
    result = a + b
elif op == "-":
    result = a - b
elif op == "*":
    result = a * b
else:
    result = a / b
print(f"{result:.3f}")
