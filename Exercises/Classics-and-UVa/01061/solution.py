import sys

def main():
    raw = sys.stdin.read().split("\n")
    lines = [ln.rstrip("\r") for ln in raw]
    while lines and lines[-1] == "":
        lines.pop()
    if not lines:
        lines = [""]
    out = []
    for line in lines:
        if line.count(",") != 5:
            out.append("Invalid")
        else:
            fields = line.split(",")
            out.append(str(sum(1 for f in fields if f.strip() == "")))
    sys.stdout.write("\n".join(out))

main()
