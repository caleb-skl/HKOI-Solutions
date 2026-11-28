import sys
toks = sys.stdin.read().split()
A = int(toks[0]); op1 = toks[1]; B = int(toks[2]); op2 = toks[3]; C = int(toks[4])
def apply(x, op, y):
    if op == '+': return x + y
    if op == '-': return x - y
    return x * y
if op2 == '*' and op1 != '*':
    print(apply(A, op1, B * C))
else:
    print(apply(apply(A, op1, B), op2, C))
