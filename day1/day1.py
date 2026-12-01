from collections import Counter
from math import prod

with open("input.txt") as f:
    data = f.read().splitlines()

common_3 = Counter(data).most_common()[0:3]
least_3 = Counter(data).most_common()[:-4:-1]

result = prod(int(item) for item, _ in common_3)
print(result)
result = prod(int(item) for item, _ in least_3)
print(result)