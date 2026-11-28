import sys

def main():
    data = sys.stdin.buffer.read().split()
    if len(data) < 3:
        return
    it = iter(data)
    N = int(next(it)); M = int(next(it)); Q = int(next(it))
    student_courses = {}
    course_students = {}
    out = []
    for _ in range(Q):
        try:
            cmd = next(it).decode()
        except StopIteration:
            break
        if cmd == "ADD":
            s = int(next(it)); c = int(next(it))
            sc = student_courses.setdefault(s, set())
            if c not in sc:
                sc.add(c)
                course_students.setdefault(c, set()).add(s)
        elif cmd == "DROP":
            s = int(next(it)); c = int(next(it))
            sc = student_courses.get(s)
            if sc and c in sc:
                sc.discard(c)
                course_students[c].discard(s)
        elif cmd == "PRINTS":
            s = int(next(it))
            sc = student_courses.get(s)
            if sc:
                out.append(" ".join(map(str, sorted(sc))))
            else:
                out.append("NIL")
        elif cmd == "PRINTC":
            c = int(next(it))
            cs = course_students.get(c)
            if cs:
                out.append(" ".join(map(str, sorted(cs))))
            else:
                out.append("NIL")
    sys.stdout.write("\n".join(out))

main()
