import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if len(data) < 2:
        return
    n, d = data[0], data[1]
    intpart, rem = divmod(n, d)
    if rem == 0:
        print(intpart)
        return
    digits = []
    seen = {}  # remainder -> position of the digit it produced
    while rem != 0 and rem not in seen:
        seen[rem] = len(digits)
        rem *= 10
        digits.append(str(rem // d))
        rem %= d
    if rem == 0:
        print(f"{intpart}." + "".join(digits))
    else:
        start = seen[rem]
        print(f"{intpart}." + "".join(digits[:start]) + "[" + "".join(digits[start:]) + "]")

main()
