import sys

def main():
    lines = [ln.strip() for ln in sys.stdin.read().split("\n") if ln.strip() != ""]
    if len(lines) < 2:
        return
    a_str = lines[0]
    b_str = lines[1]
    A = int(a_str)
    B = int(b_str)
    C = A - B
    W = max(len(a_str), len(b_str)) + 1
    line1 = a_str.rjust(W)
    line2 = "-" + b_str.rjust(W - 1)
    line3 = "-" * W
    sign = "-" if C < 0 else " "
    line4 = sign + str(abs(C)).rjust(W - 1)
    sys.stdout.write("\n".join([line1, line2, line3, line4]))

main()
