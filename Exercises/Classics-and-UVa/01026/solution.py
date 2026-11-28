import sys

def main():
    sys.set_int_max_str_digits(100000)
    lines = [ln.strip() for ln in sys.stdin.read().split("\n") if ln.strip()]
    if len(lines) < 2:
        return
    print(int(lines[0]) * int(lines[1]))

main()
