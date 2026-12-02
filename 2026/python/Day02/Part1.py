import sys


def main():
    file = sys.argv[1] if len(sys.argv) > 1 else 'input.txt'
    data = list(open(file).read().strip())

    loc = 0
    spots = list('roygbv')
    dist = 0

    for c in data:
        if c == spots[loc]:
            dist += 6
        else:
            tmp = 0
            while c != spots[loc]:
                loc = (loc + 1) % 6
                tmp += 1
            dist += tmp

    print(dist)

    return 0


if __name__ == '__main__':
    main()
