import random

with open('massive.trace', 'w') as f:
    for i in range(100000):
        # Simulate real CPU behavior: mostly sequential, some random jumps
        op = 'L' if i % 5 != 0 else 'S'
        addr = 0x400000 + (i % 50) * 8 if i % 10 < 8 else 0x800000 + random.randint(0, 100) * 8
        f.write(f" {op} {hex(addr)[2:]},4\n")

print("Successfully generated massive.trace with 100,000 lines.")
