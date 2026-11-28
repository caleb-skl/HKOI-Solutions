import sys

def main():
    data = sys.stdin.read().split()
    s = data[1] if len(data) > 1 else ""
    print("Yes" if s.count("0") == s.count("1") else "No")

main()
