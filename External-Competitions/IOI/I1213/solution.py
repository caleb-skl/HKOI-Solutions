# IOI 2012 "Crayfish Scrivener" (HKOI version) -- grader task.
# Implement Init(), TypeLetter(L), UndoCommands(U), GetLetter(P).
#
# Semantics (as the page's worked example shows): the commands
# form a history; UndoCommands(U) restores the text to what it was
# U commands ago and is itself a command in the history -- so
# undoing an undo redoes it. GetLetter is not a command.
#
# Persistent rope: every TypeLetter creates a node holding the
# letter, a pointer to the previous tail node, and the text
# length. hist[k] is the tail node after the k-th command, so
# UndoCommands(U) appends hist[len(hist)-1-U] as the new tail.
# GetLetter(P) climbs from the current tail to the ancestor whose
# length is P+1, using binary lifting.

_MAXLOG = 21

class _Node:
    __slots__ = ("ch", "depth", "up")
    def __init__(self, ch, prev):
        self.ch = ch
        self.depth = (prev.depth + 1) if prev is not None else 1
        self.up = [None] * _MAXLOG
        self.up[0] = prev
        for k in range(1, _MAXLOG):
            mid = self.up[k - 1]
            self.up[k] = mid.up[k - 1] if mid is not None else None

_hist = [None]  # tail node per command; index 0 = empty text

def Init():
    global _hist
    _hist = [None]

def TypeLetter(L):
    _hist.append(_Node(L, _hist[-1]))

def UndoCommands(U):
    _hist.append(_hist[len(_hist) - 1 - U])

def GetLetter(P):
    node = _hist[-1]
    diff = node.depth - (P + 1)
    bit = 0
    while diff:
        if diff & 1:
            node = node.up[bit]
        diff >>= 1
        bit += 1
    return node.ch
