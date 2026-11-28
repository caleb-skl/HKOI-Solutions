W, H = map(float, input().split())
bmi = W / H ** 2
print(f"{bmi:.3f}")
if bmi < 18.5:
    print("Underweight")
elif bmi < 24:
    print("Normal")
elif bmi < 28:
    print("Overweight")
else:
    print("Obese")
