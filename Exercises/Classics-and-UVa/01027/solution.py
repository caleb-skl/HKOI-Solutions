import sys
import math

def main():
    sys.set_int_max_str_digits(100000)
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    print(math.factorial(int(data[0])))

main()
