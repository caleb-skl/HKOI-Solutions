import sys

def main():
    lines = sys.stdin.read().split("\n")
    out_lines = []
    opening = True
    for line in lines:
        buf = []
        i = 0
        while i < len(line):
            ch = line[i]
            if ch == "\\" and i + 1 < len(line):
                # A backslash and the character after it (e.g. \" or a TeX
                # command) pass through unchanged and never toggle a quote.
                buf.append(line[i:i + 2])
                i += 2
                continue
            if ch == '"':
                buf.append("``" if opening else "''")
                opening = not opening
            else:
                buf.append(ch)
            i += 1
        out_lines.append("".join(buf))
        if line.strip() == "\\endinput":
            break
    sys.stdout.write("\n".join(out_lines))

main()
