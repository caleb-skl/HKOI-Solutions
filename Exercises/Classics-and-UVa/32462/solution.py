import sys

def largest_rectangle(h):
    stack = []  # indices with increasing heights
    best = 0
    n = len(h)
    for i in range(n + 1):
        cur = h[i] if i < n else 0
        while stack and h[stack[-1]] > cur:
            height = h[stack.pop()]
            left = stack[-1] + 1 if stack else 0
            width = i - left
            if height * width > best:
                best = height * width
        stack.append(i)
    return best

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    out = []
    i = 0
    while i < len(data):
        n = data[i]
        i += 1
        h = data[i:i + n]
        i += n
        if len(h) < n:
            break
        out.append(str(largest_rectangle(h)))
    sys.stdout.write("\n".join(out))

main()
