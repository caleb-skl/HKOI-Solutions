import sys

def valid(s):
    n = len(s)
    if n == 0:
        return False
    stack = []  # each entry: [tag_name, has_child]
    top_items = 0
    i = 0
    while i < n:
        ch = s[i]
        if ch == "<":
            if i + 1 < n and s[i + 1] == "/":
                # closing tag
                j = i + 2
                name = []
                while j < n and "a" <= s[j] <= "z" and len(name) < 4:
                    name.append(s[j])
                    j += 1
                if not (1 <= len(name) <= 3) or j >= n or s[j] != ">":
                    return False
                name = "".join(name)
                if not stack or stack[-1][0] != name or not stack[-1][1]:
                    return False
                stack.pop()
                if stack:
                    stack[-1][1] = True
                else:
                    top_items += 1
                i = j + 1
            else:
                j = i + 1
                name = []
                while j < n and "a" <= s[j] <= "z" and len(name) < 4:
                    name.append(s[j])
                    j += 1
                if not (1 <= len(name) <= 3) or j >= n or s[j] != ">":
                    return False
                stack.append(["".join(name), False])
                i = j + 1
        elif ("a" <= ch <= "z") or ("A" <= ch <= "Z"):
            while i < n and (("a" <= s[i] <= "z") or ("A" <= s[i] <= "Z")):
                i += 1
            if stack:
                stack[-1][1] = True
            else:
                top_items += 1
        else:
            return False
    return not stack and top_items >= 1

def main():
    raw = sys.stdin.read()
    lines = raw.split("\n")
    if lines and lines[-1] == "":
        lines.pop()
    lines = [ln.rstrip("\r") for ln in lines]
    if not lines:
        return
    first = lines[0].strip()
    out = []
    if first.isdigit() and int(first) >= 1 and len(lines) - 1 >= int(first):
        t = int(first)
        for ln in lines[1:1 + t]:
            out.append("Yes" if valid(ln) else "No")
    else:
        out.append("Yes" if valid(lines[0]) else "No")
    sys.stdout.write("\n".join(out))

main()
