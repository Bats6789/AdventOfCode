/*
 * Name: Part2.c
 * Auth: Blake Wingard - bats23456789@gmail.com
 * Desc: Part 2 for day 2 of AOC.
 * Vers: 1.0.0 12/02/2026 CBW - Original code.
 */
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    FILE *file;
    char c;
    int dist = 0;
    char *targets = "rvbgyo";
    size_t loc = 0;
	int counts[256] = {0};
	int last_traveled = -1;

    if (argc < 2) {
        fprintf(stderr, "ERROR: Not enough inputs\n");
        return EXIT_FAILURE;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "ERROR: can not open %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    while ((c = fgetc(file)) != EOF && c != '\n' && c != '\r') {
		counts[c] += 1;
    }

	for (size_t i = 0; i < 6; ++i) {
		if (counts[targets[i]] != 0) {
			dist += (counts[targets[i]] - 1) * 6;

			if (last_traveled == -1) {
				dist += 6;
			} else {
				dist += 6 - (i - last_traveled);
			}

			last_traveled = i;
		}
	}

    printf("%d\n", dist);

    return EXIT_SUCCESS;
}
