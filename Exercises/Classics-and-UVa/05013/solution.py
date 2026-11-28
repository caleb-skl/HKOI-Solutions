import sys
from itertools import combinations

def main():
    raw = sys.stdin.read().split("\n")
    lines = [ln.rstrip("\r") for ln in raw if ln.strip() != ""]
    if not lines:
        return
    n = int(lines[0].strip())
    students = []
    for ln in lines[1:1 + n]:
        parts = ln.rsplit(None, 2)
        name = parts[0]
        sex = parts[1]
        score = int(parts[2])
        students.append((name, sex, score))
    best_key = None
    best_team = None
    for trio in combinations(range(n), 3):
        total = sum(students[i][2] for i in trio)
        has_girl = any(students[i][1] == "F" for i in trio)
        key = total * 11 if has_girl else total * 10
        if best_key is None or key > best_key:
            best_key = key
            best_team = trio
    names = sorted(students[i][0] for i in best_team)
    sys.stdout.write("\n".join(names))

main()
