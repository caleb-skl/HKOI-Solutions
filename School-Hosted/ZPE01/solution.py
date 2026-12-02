import sys

# ZPE01 Career Talk: validate form and class; the talk
# is for F.5A and F.6A only.
def main():
    data = sys.stdin.read().split()
    print("Form(1-6)?")
    if not data:
        return
    try:
        form = int(data[0])
    except ValueError:
        form = -1
    if form < 1 or form > 6:
        print("Invalid form. Program terminated.")
        return
    print("Class(A-E)?")
    clss = data[1][0] if len(data) > 1 and data[1] else ""
    if clss not in "ABCDE":
        print("Invalid class. Program terminated.")
        return
    print(f"You are in F.{form}{clss}.")
    if clss == "A" and form in (5, 6):
        print("You are welcome to the talk.")
    else:
        print("You cannot join the talk.")

main()
