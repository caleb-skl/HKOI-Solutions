import sys

# ZPE02WD Test Statistics: read marks until -1, then
# report count, total and average (one decimal place,
# as the sample shows).
def main():
    tokens = sys.stdin.read().split()
    marks = []
    for t in tokens:
        try:
            m = float(t)
        except ValueError:
            continue
        if m == -1:
            break
        marks.append(m)
    print("Input test marks (enter -1 to stop input):")
    for i in range(len(marks) + 1):
        print(f"Test {i + 1}?")
    total = sum(marks)
    count = len(marks)
    average = total / count if count else 0.0
    print(f"Number of tests = {count}")
    print(f"Total mark = {total:.1f}")
    print(f"Average mark = {average:.1f}")

main()
