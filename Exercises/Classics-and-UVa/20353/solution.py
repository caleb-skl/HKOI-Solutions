import sys

def count_distinct_palindromes(s):
    n = len(s)
    seen = set()
    for i in range(n):
        for j in range(i + 1, n + 1):
            sub = s[i:j]
            if sub == sub[::-1]:
                seen.add(sub)
    return len(seen)

def main():
    out = []
    for ln in sys.stdin.read().split("\n"):
        s = ln.strip()
        if s == "END":
            break
        if not s:
            continue
        out.append(f"The string '{s}' contains {count_distinct_palindromes(s)} palindromes.")
    sys.stdout.write("\n".join(out))

main()
