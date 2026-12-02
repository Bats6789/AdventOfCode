import sys
from collections import Counter
import math


def main():
    file = sys.argv[1] if len(sys.argv) > 1 else 'input.txt'
    data = Counter(list(map(int, open(file).read().strip().split('\n'))))
    most_common = [el[0] for el in data.most_common()[:-4:-1]]

    print(math.prod(most_common))

    return 0


if __name__ == '__main__':
    main()
