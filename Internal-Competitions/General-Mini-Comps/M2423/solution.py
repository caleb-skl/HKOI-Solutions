import sys
sys.setrecursionlimit(1 << 25)

# M2423 Sieving Numbers. The remaining numbers form a divisor-closed
# set A, and the given lists define the divisibility poset on the
# labels. Values are assigned in increasing order (proper divisors
# always come first). A label's signature is the tuple of labels
# already assigned to its divisors, together with the number of its
# still-unassigned multiples; a value's signature is the same data
# read off A. Matching signatures bucket by bucket recovers the
# assignment; the rare ambiguous buckets are resolved by
# backtracking, and the result is verified in full before printing.

def solve() -> None:
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    it = iter(data)
    M = next(it)
    A = [next(it) for _ in range(M)]
    B = []
    revB = [[] for _ in range(M)]
    for i in range(M):
        k = next(it)
        row = [next(it) - 1 for _ in range(k)]
        B.append(row)
        for j in row:
            revB[j].append(i)
    maxA = A[-1] if A else 0
    posInA = {v: i for i, v in enumerate(A)}
    present = [False] * (maxA + 1)
    for v in A:
        present[v] = True
    # proper divisors of each value (as A-indices), and remaining-multiple counts
    divisorsOf = [[] for _ in range(M)]
    remUpVal = [0] * M
    for d in A:
        di = posInA[d]
        cnt = 0
        m = d + d
        while m <= maxA:
            if present[m]:
                divisorsOf[posInA[m]].append(di)
                cnt += 1
            m += d
        remUpVal[di] = cnt
    remUpLab = [len(B[i]) for i in range(M)]

    # state
    assignVal = [-1] * M      # A-index -> label
    assignLab = [-1] * M      # label -> A-index
    assignedDiv = [[] for _ in range(M)]  # label -> labels of its divisors (in assignment order)

    from collections import defaultdict
    buckets = defaultdict(set)
    for i in range(M):
        buckets[((), remUpLab[i])].add(i)

    def bucket_key_label(i):
        return (tuple(assignedDiv[i]), remUpLab[i])

    def move_label(i, oldkey):
        nk = bucket_key_label(i)
        if nk != oldkey:
            buckets[oldkey].discard(i)
            buckets[nk].add(i)

    def do_assign(ai, lab, journal):
        # journal records undo info: list of operations
        assignVal[ai] = lab
        assignLab[lab] = ai
        buckets[bucket_key_label(lab)].discard(lab)
        journal.append(("assign", ai, lab))
        # lab's value divides B[lab] labels: their divisor lists grow
        for j in B[lab]:
            oldkey = bucket_key_label(j)
            assignedDiv[j].append(lab)
            journal.append(("div", j))
            if assignLab[j] < 0:
                move_label(j, oldkey)
        # labels dividing lab: their remaining-up counts drop
        for i in revB[lab]:
            if assignLab[i] < 0:
                oldkey = bucket_key_label(i)
                remUpLab[i] -= 1
                journal.append(("up", i))
                move_label(i, oldkey)
        # values: the proper divisors of A[ai] lose a remaining multiple
        for d in divisorsOf[ai]:
            remUpVal[d] -= 1
            journal.append(("upval", d))

    def undo(journal):
        for op in reversed(journal):
            if op[0] == "assign":
                _, ai, lab = op
                assignVal[ai] = -1
                assignLab[lab] = -1
                buckets[bucket_key_label(lab)].add(lab)
            elif op[0] == "div":
                assignedDiv[op[1]].pop()
            elif op[0] == "up":
                remUpLab[op[1]] += 1
            elif op[0] == "upval":
                remUpVal[op[1]] += 1
        # buckets for labels whose keys changed during undo are repaired by caller via rebuild

    def rebuild_buckets():
        buckets.clear()
        for i in range(M):
            if assignLab[i] < 0:
                buckets[bucket_key_label(i)].add(i)

    def dfs(ai):
        if ai == M:
            return True
        divLabels = tuple(assignVal[d] for d in divisorsOf[ai])
        key = (divLabels, remUpVal[ai])
        cands = list(buckets.get(key, ()))
        for lab in cands:
            journal = []
            do_assign(ai, lab, journal)
            if dfs(ai + 1):
                return True
            undo(journal)
            rebuild_buckets()
        return False

    ok = dfs(0)
    assert ok, "no consistent assignment found"
    ans = [A[assignLab[i]] for i in range(M)]
    # full verification
    for i in range(M):
        a = ans[i]
        got = sorted(j for j in range(M) if j != i and ans[j] % a == 0)
        assert got == sorted(B[i]), f"verification failed at label {i + 1}"
    sys.stdout.write(" ".join(map(str, ans)) + "\n")

if __name__ == "__main__":
    solve()
