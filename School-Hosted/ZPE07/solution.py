import sys

# ZPE07 Test Marks Handling: for six fixed students,
# read three test marks each; list those whose average
# is below 50; report the student with the lowest
# average (equivalently the lowest total, as every
# student has three tests) to one decimal place.
name = ['John Chan', 'Tim Tong', 'Regina Lau', 'Danny Tsang', 'Roy Leung',
        "Jo Lee"]

def main():
    tokens = [int(t) for t in sys.stdin.read().split()]
    total = [0] * 6
    pos = 0
    for i in range(6):
        print('Enter the three test marks for', name[i], ':')
        t1, t2, t3 = tokens[pos], tokens[pos + 1], tokens[pos + 2]
        pos += 3
        total[i] = t1 + t2 + t3
    print()
    print('Students failed:')
    for i in range(6):
        if total[i] / 3 < 50:
            print(name[i])
    print()
    min_ndx = 0
    for i in range(6):
        if total[i] < total[min_ndx]:
            min_ndx = i
    print("{}{}{:.1f}{}".format(name[min_ndx],
                                ' got the lowest average mark (',
                                total[min_ndx] / 3, ')'))

main()
