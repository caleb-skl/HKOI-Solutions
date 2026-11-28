import sys
battery, temperature, door_open, code_ok, fuel, reserve = map(int, input().split())
print("Launch checks")
if battery < 20 or temperature > 80:
    print("Stopped: power")
    sys.exit()
print("Power check passed")
if door_open:
    print("Stopped: access")
    sys.exit()
if not code_ok:
    print("Stopped: code")
    sys.exit()
if fuel < reserve:
    print("Stopped: fuel")
    sys.exit()
print("Launch ready")
