import sys

def main():
    lines = sys.stdin.read().split("\n")
    if len(lines) < 2:
        print(0)
        return
    s, t = lines[0], lines[1]
    if not t:
        print(0)
        return
    count = 0
    start = 0
    while True:
        j = s.find(t, start)
        if j == -1:
            break
        count += 1
        start = j + 1
    print(count)

main()
