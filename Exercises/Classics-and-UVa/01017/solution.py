import sys

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    cars = data[1:1 + n]
    last = [0, 0]  # last (largest) car number placed on each road
    choice = []
    for x in cars:
        if x > last[0]:
            last[0] = x
            choice.append(1)
        elif x > last[1]:
            last[1] = x
            choice.append(2)
        else:
            print("NO")
            return
    print("YES")
    print(" ".join(map(str, choice)))

main()
