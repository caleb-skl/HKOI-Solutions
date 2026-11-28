import sys
from decimal import Decimal, ROUND_HALF_UP

def place(line, text, end_col):
    # Put text so that its last character lands on 1-based column end_col.
    start = end_col - len(text)
    for i, ch in enumerate(text):
        line[start + i] = ch

def main():
    rows = [ln.split() for ln in sys.stdin.read().split("\n") if ln.strip()]
    if not rows:
        return
    idx = 0
    n = int(rows[idx][0]); idx += 1
    capacity = {}
    for _ in range(n):
        capacity[rows[idx][0]] = int(rows[idx][1]); idx += 1
    s = int(rows[idx][0]); idx += 1
    students = []
    for _ in range(s):
        r = rows[idx]; idx += 1
        students.append((r[0], [r[1], r[2], r[3]], Decimal(r[4])))
    # Highest scores first; ties keep the input order (the page gives no
    # tie-break rule).
    students.sort(key=lambda st: -st[2])
    members = {code: [] for code in capacity}
    for _, choices, score in students:
        for code in choices:
            if code in capacity and len(members[code]) < capacity[code]:
                members[code].append(score)
                break
    out = []
    header = [" "] * 42
    place(header, "School", 6)
    place(header, "No. of students", 25)
    place(header, "Average score", 42)
    out.append("".join(header))
    out.append("*" * 42)
    for code in sorted(capacity, key=lambda c: (len(c), c)):
        scores = members[code]
        if scores:
            avg = (sum(scores) / len(scores)).quantize(Decimal("0.01"), rounding=ROUND_HALF_UP)
            avg_s = f"{avg:.2f}"
        else:
            avg_s = "0.00"
        line = [" "] * 42
        place(line, code, 4)
        place(line, str(len(scores)), 18)
        place(line, avg_s, 38)
        out.append("".join(line))
    sys.stdout.write("\n".join(out))

main()
