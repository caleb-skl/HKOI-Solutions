# IOI 2016 "Unscrambling a Messy Bug" (HKOI version) — grader task.
# Implement restore_permutation(n, w, r, add_element, compile_set,
# check_element) -> list p.
#
# Scheme (uses at most (b * n) / 2 writes and b * n reads, where
# b = log2(n)): work with dyadic intervals of bit positions. For every
# dyadic interval P and every position i in the LEFT half of P, add the
# element char(P) - e_i (the characteristic vector of P with bit i
# cleared). After compile_set(), determine for each output position j
# which half of [0, n) contains p_j: the vector char(all positions) - e_j
# was transformed from char([0, n)) - e_{p_j}, which was added iff p_j
# lies in the left half. Recurse top-down on both halves in parallel:
# knowing the set S of output positions whose p-values lie in an
# interval P, one check per position (char(S) - e_j) tells which half
# of P each p_j is in. After b levels every p_j is known exactly.

def restore_permutation(n, w, r, add_element, compile_set, check_element):
    def bits(vec_positions, n):
        s = ["0"] * n
        for pos in vec_positions:
            s[pos] = "1"
        return "".join(s)
    # ---- writes: for every dyadic interval, clear each left-half bit
    size = 1
    intervals = []
    while size <= n:
        for start in range(0, n, size):
            intervals.append((start, start + size))
        size *= 2
    for (a, b) in intervals:
        if b - a < 2:
            continue
        mid = (a + b) // 2
        base = set(range(a, b))
        for i in range(a, mid):
            add_element(bits(base - {i}, n))
    compile_set()
    # ---- reads: top-down splitting
    # groups: list of (interval (a, b), list of output positions j with
    # p_j in [a, b))
    result = [None] * n
    groups = [((0, n), list(range(n)))]
    while groups:
        new_groups = []
        for (a, b), js in groups:
            if b - a == 1:
                result[js[0]] = a
                continue
            mid = (a + b) // 2
            left_js = []
            right_js = []
            charset = set(js)
            for j in js:
                y = bits(charset - {j}, n)
                if check_element(y):
                    left_js.append(j)
                else:
                    right_js.append(j)
            new_groups.append(((a, mid), left_js))
            new_groups.append(((mid, b), right_js))
        groups = new_groups
    return result
