import sys

def main():
    lines = sys.stdin.read().split("\n")
    db = {}  # record -> {field: [lines]}
    out = []

    def expand_records(spec):
        if spec == "*":
            return sorted(db.keys())
        return spec.split(",")

    def expand_fields(spec, union_source=True):
        if spec == "*":
            allf = set()
            for rec in db.values():
                allf.update(rec.keys())
            return sorted(allf)
        return spec.split(",")

    i = 0
    total = len(lines)
    while i < total:
        line = lines[i]
        i += 1
        if not line.strip():
            continue
        parts = line.split()
        cmd = parts[0]
        if cmd == "done":
            break
        if cmd == "append":
            rlist = parts[1].split(",")
            flist = parts[2].split(",")
            text = []
            while i < total and lines[i] != ".":
                text.append(lines[i])
                i += 1
            i += 1  # skip the terminating dot
            for r in rlist:
                rec = db.setdefault(r, {})
                for f in flist:
                    rec.setdefault(f, []).extend(text)
        elif cmd == "show":
            rstar = parts[1] == "*"
            records = expand_records(parts[1])
            fields = expand_fields(parts[2])
            if rstar:
                out.append("*")
            for r in records:
                rec = db.get(r)
                for f in fields:
                    out.append(r)
                    out.append(f)
                    if rec is not None and f in rec:
                        out.extend(rec[f])
                    else:
                        out.append("NO DATA")
                    out.append(".")
            if rstar:
                out.append("*")
        elif cmd == "rem":
            rlist = parts[1].split(",") if parts[1] != "*" else list(db.keys())
            flist = parts[2].split(",") if len(parts) > 2 else ["*"]
            for r in rlist:
                rec = db.get(r)
                if rec is None:
                    continue
                targets = list(rec.keys()) if flist == ["*"] else flist
                for f in targets:
                    rec.pop(f, None)
                if not rec:
                    del db[r]
        elif cmd == "delete":
            rlist = parts[1].split(",") if parts[1] != "*" else list(db.keys())
            if len(parts) > 2 and parts[2] == "*":
                for r in rlist:
                    db.pop(r, None)
            else:
                flist = parts[2].split(",") if len(parts) > 2 else ["*"]
                for r in rlist:
                    rec = db.get(r)
                    if rec is None:
                        continue
                    targets = list(rec.keys()) if flist == ["*"] else flist
                    for f in targets:
                        rec.pop(f, None)
                    if not rec:
                        del db[r]
    sys.stdout.write("\n".join(out))

main()
