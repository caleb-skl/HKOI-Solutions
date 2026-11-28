expression = input().strip()
answer = False
for i, ch in enumerate(expression):
    if ch in '<=>' and i > 0:
        A = int(expression[:i])
        B = int(expression[i + 1:])
        if ch == '<':
            answer = A < B
        elif ch == '>':
            answer = A > B
        else:
            answer = A == B
        break
print("True" if answer else "False")
