import sys

def main():
    lines = sys.stdin.read().split("\n")
    if not lines:
        return
    n = int(lines[0].strip())
    para = lines[1:1 + n]
    ambiguous = False
    for i, line in enumerate(para):
        if i > 0 and line.startswith(" "):
            ambiguous = True  # blank before the first word of a non-first line
        if i < n - 1 and line.endswith(" "):
            ambiguous = True  # blank after the last word of a non-last line
    if ambiguous:
        print("Ambiguous.")
        return
    words = []
    for line in para:
        words.extend(line.split())
    print(" ".join(words))

main()
