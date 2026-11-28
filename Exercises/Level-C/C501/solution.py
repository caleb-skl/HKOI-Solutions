import sys

def main():
    lines = sys.stdin.read().split("\n")
    if not lines:
        return
    s = lines[0].rstrip("\r")
    m = int(lines[1].split()[0])
    left = list(s)   # characters left of the cursor, in order
    right = []       # characters right of the cursor, reversed (nearest first)
    for line in lines[2:2 + m]:
        if not line:
            continue
        c = line[0]
        if c == "L":
            if left:
                right.append(left.pop())
        elif c == "R":
            if right:
                left.append(right.pop())
        elif c == "B":
            if left:
                left.pop()
        elif c == "P":
            left.append(line[2])
    sys.stdout.write("".join(left) + "".join(reversed(right)))

main()
