import sys

def main():
    n = int(sys.stdin.read().split()[0])
    s = "a"
    for i in range(2, n + 1):
        s = s + chr(ord("a") + i - 1) + s
    print(s)

main()
