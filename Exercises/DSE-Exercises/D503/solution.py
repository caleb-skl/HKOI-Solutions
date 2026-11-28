import sys
heights = list(map(int, sys.stdin.read().split()))[:6]
W = 25
lines = ["+" + "-" * W + "+"]
for level in range(10, 0, -1):
    row = [" "] * W
    for i, h in enumerate(heights):
        if h >= level:
            start = 1 + i * 4
            for k in range(3):
                row[start + k] = "#"
    lines.append("|" + "".join(row) + "|")
lines.append("+" + "-" * W + "+")
chart = "\n".join(lines) + "\n"
with open("chart.txt", "w") as f:
    f.write(chart)
print(chart, end="")
