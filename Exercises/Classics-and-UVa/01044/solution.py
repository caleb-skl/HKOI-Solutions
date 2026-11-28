import sys

def main():
    s = sys.stdin.read().strip()
    if not s:
        return
    sys.set_int_max_str_digits(1000000)
    m = int(s)
    print(m.bit_length())

main()
