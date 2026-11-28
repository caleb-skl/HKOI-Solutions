# IOI 2015 "Scales" (HKOI version) — grader task.
# Implement order(N, X, getHeaviest, getMedian, getNextLightest) and
# return the list W of coin labels in increasing order of weight.
#
# Comparing two coins A and B: pick any third coin C. getHeaviest and
# getMedian on (A, B, C) identify the heaviest and the median of the
# three, hence also the lightest, hence the order of A and B. With a
# comparison oracle, any comparison sort works; this implementation
# uses merge sort. It uses about 2 * N log N grader calls — correct,
# though not call-optimal (the task's scoring rewards very few calls).

def order(N, X, getHeaviest, getMedian, getNextLightest):
    coins = list(X)
    if N <= 2:
        # with fewer than 3 coins no grader query is legal (every
        # query needs 3 or 4 distinct coins), so nothing can be
        # determined; return the coins as given
        return coins
    if N == 3:
        a, b, c = coins
        h = getHeaviest(a, b, c)
        m = getMedian(a, b, c)
        l = a + b + c - h - m if False else [x for x in coins if x != h and x != m][0]
        return [l, m, h]
    # a fixed third coin for comparisons (any coin distinct from the
    # two being compared; use the last coin unless it is one of them)
    def less(a, b):
        # is coin a lighter than coin b?
        c = coins[-1] if coins[-1] != a and coins[-1] != b else coins[0]
        if c == a or c == b:
            c = [x for x in coins if x != a and x != b][0]
        h = getHeaviest(a, b, c)
        if h == a:
            return False
        if h == b:
            return True
        # h == c: a and b are the two lighter ones; the median of the
        # three is the heavier of a and b
        m = getMedian(a, b, c)
        return m == b
    # merge sort using less()
    def msort(arr):
        if len(arr) <= 1:
            return arr
        mid = len(arr) // 2
        L = msort(arr[:mid])
        R = msort(arr[mid:])
        out = []
        i = j = 0
        while i < len(L) and j < len(R):
            if less(L[i], R[j]):
                out.append(L[i]); i += 1
            else:
                out.append(R[j]); j += 1
        return out + L[i:] + R[j:]
    return msort(coins)
