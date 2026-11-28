import sys

def letters_only(s):
    return "".join(ch.lower() for ch in s if ch.isalpha())

def main():
    lines = sys.stdin.read().split("\n")
    a_raw = lines[0] if len(lines) > 0 else ""
    b_raw = lines[1] if len(lines) > 1 else ""
    a = letters_only(a_raw)
    b = letters_only(b_raw)
    if a < b:
        print("A")
    elif a > b:
        print("B")
    else:
        print("=")

main()
