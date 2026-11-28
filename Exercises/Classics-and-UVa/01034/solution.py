import sys

def evaluate(expr):
    # Grammar:
    #   expr   := term ('+' term)*
    #   term   := factor ('*' factor)*
    #   factor := atom ('^' factor)?       (power is right-associative)
    #   atom   := digit | '(' expr ')'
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
        base = parse_atom()
        if pos < len(expr) and expr[pos] == "^":
            pos += 1
            return base ** parse_factor()
        return base
    def parse_atom():
        nonlocal pos
        if expr[pos] == "(":
            pos += 1
            v = parse_expr()
            pos += 1  # consume ')'
            return v
        v = int(expr[pos])
        pos += 1
        return v
    return parse_expr()

def main():
    lines = [ln.strip() for ln in sys.stdin.read().split("\n") if ln.strip()]
    if not lines:
        return
    n = int(lines[0])
    out = [str(evaluate(lines[1 + i])) for i in range(n)]
    sys.stdout.write("\n".join(out))

main()
