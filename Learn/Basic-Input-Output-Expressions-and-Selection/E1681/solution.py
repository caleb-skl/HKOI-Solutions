A = int(input())
B = int(input())
C = int(input())
if A + B > C and A + C > B and B + C > A:
    if A == B == C:
        print("Equilateral")
    elif A == B or B == C or A == C:
        print("Isosceles")
    else:
        print("Scalene")
else:
    print("Not a Triangle")
