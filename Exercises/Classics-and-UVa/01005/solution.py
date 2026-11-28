import sys

def reversed_name(name):
    if name.endswith(".mp3"):
        return name[:-4][::-1] + ".mp3"
    return name[::-1]

def main():
    lines = sys.stdin.read().split("\n")
    if not lines:
        return
    n = int(lines[0].strip())
    names = [lines[1 + i] for i in range(n)]
    rev = [reversed_name(x) for x in names]
    if len(set(rev)) != len(rev):
        print("CHEATING")
    else:
        sys.stdout.write("\n".join(rev))

main()
