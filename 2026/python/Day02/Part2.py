import sys
from collections import Counter


def main():
    file = sys.argv[1] if len(sys.argv) > 1 else 'input.txt'
    data = list(open(file).read().strip())

    counts = Counter(data)

    last_traveled = -1
    dist = 0

    for i, c in enumerate('rvbgyo'):
        if c in counts.keys():
            dist += (counts[c] - 1) * 6
            if last_traveled == -1:
                dist += 6
            else:
                dist += 6 - (i - last_traveled)
            last_traveled = i

    print(dist)

    return 0


if __name__ == '__main__':
    main()
