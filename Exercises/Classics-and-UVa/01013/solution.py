import sys
from datetime import datetime
from decimal import Decimal

def to_dt(date_s, time_s):
    dd, mm, yy = int(date_s[0:2]), int(date_s[2:4]), int(date_s[4:6])
    hh, mi, ss = int(time_s[0:2]), int(time_s[2:4]), int(time_s[4:6])
    return datetime(2000 + yy, mm, dd, hh, mi, ss)

def main():
    rows = [ln.split() for ln in sys.stdin.read().split("\n") if ln.strip()]
    if not rows:
        return
    c, d = int(rows[0][0]), int(rows[0][1])
    plans = {}
    idx = 1
    for _ in range(c):
        acct, free, rate = rows[idx][0], int(rows[idx][1]), Decimal(rows[idx][2])
        idx += 1
        # The basic fee is not in the input; it follows from the plan:
        # 0 free minutes is Plan A ($50); 100 free minutes is Plan B ($80).
        basic = Decimal("50") if free == 0 else Decimal("80")
        plans[acct] = (free, rate, basic)
    minutes = {acct: 0 for acct in plans}
    for _ in range(d):
        acct, d1, t1, d2, t2 = rows[idx]
        idx += 1
        secs = int((to_dt(d2, t2) - to_dt(d1, t1)).total_seconds())
        minutes[acct] += -(-secs // 60)  # rounded up to the nearest minute
    out = []
    header = "Account Number" + " " * 3 + "Time Used" + " " * 9 + "Amount"
    out.append(header)
    out.append("*" * len(header))
    for acct in sorted(plans):
        free, rate, basic = plans[acct]
        used = minutes[acct]
        amount = basic + max(0, used - free) * rate
        line = f"{acct}   {used}".ljust(27) + f"{amount:.2f}"
        out.append(line)
    sys.stdout.write("\n".join(out))

main()
