import sys
from bisect import bisect_left, insort

BLOCK_LIMIT = 8192

class BlockedSortedList:
    def __init__(self):
        self.blocks = []
        self.maxes = []
        self.counts = []

    def rank_less(self, x):
        # number of elements strictly less than x
        if not self.blocks:
            return 0
        bi = bisect_left(self.maxes, x)
        if bi >= len(self.blocks):
            return sum(self.counts)
        return sum(self.counts[:bi]) + bisect_left(self.blocks[bi], x)

    def add(self, x):
        if not self.blocks:
            self.blocks.append([x])
            self.maxes.append(x)
            self.counts.append(1)
            return
        bi = bisect_left(self.maxes, x)
        if bi >= len(self.blocks):
            bi = len(self.blocks) - 1
        insort(self.blocks[bi], x)
        self.counts[bi] += 1
        self.maxes[bi] = self.blocks[bi][-1]
        if len(self.blocks[bi]) > BLOCK_LIMIT:
            blk = self.blocks[bi]
            half = len(blk) // 2
            left, right = blk[:half], blk[half:]
            self.blocks[bi:bi + 1] = [left, right]
            self.maxes[bi:bi + 1] = [left[-1], right[-1]]
            self.counts[bi:bi + 1] = [len(left), len(right)]

def main():
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    a = data[1:1 + n]
    sl = BlockedSortedList()
    out = []
    prev_rank = 0
    prev_b = 0
    for i, av in enumerate(a):
        if i == 0:
            b = av
        else:
            b = av + prev_rank
        sl.add(b)
        r = sl.rank_less(b) + 1
        out.append(str(r))
        prev_rank = r
        prev_b = b
    sys.stdout.write("\n".join(out))

main()
