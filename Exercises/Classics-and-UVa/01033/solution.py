import sys

def evaluate(expr):
    # Grammar (no parentheses):
    #   expr   := term ('+' term)*
    #   term   := factor ('*' factor)*
    #   factor := digit ('^' factor)?      (power is right-associative)
    pos = 0
    def parse_expr():
        nonlocal pos
        v = parse_term()
        while pos < len(expr) and expr[pos] == "+":
            pos += 1
            v += parse_term()
        return v
    def parse_term():
        nonlocal pos
        v = parse_factor()
        while pos < len(expr) and expr[pos] == "*":
            pos += 1
            v *= parse_factor()
        return v
    def parse_factor():
        nonlocal pos
        base = int(expr[pos])
        pos += 1
        if pos < len(expr) and expr[pos] == "^":
            pos += 1
            return base ** parse_factor()
        return base
    return parse_expr()

def main():
    lines = [ln.strip() for ln in sys.stdin.read().split("\n") if ln.strip()]
    if not lines:
        return
    n = int(lines[0])
    out = [str(evaluate(lines[1 + i])) for i in range(n)]
    sys.stdout.write("\n".join(out))

main()
