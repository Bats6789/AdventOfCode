/*
 * Name: Part1.c
 * Auth: Blake Wingard - bats23456789@gmail.com
 * Desc: Part 1 for day 2 of AOC.
 * Vers: 1.0.0 12/02/2026 CBW - Original code.
 */
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    FILE *file;
	char c;
	int dist = 0;
	char *spots = "roygbv";
	size_t loc = 0;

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
		if (c == spots[loc]) {
			dist += 6;
		} else {
			int tmp = 0;

			while (c != spots[loc]) {
				loc = (loc + 1) % 6;
				tmp++;
			}

			dist += tmp;
		}
	}

	printf("%d\n", dist);

    return EXIT_SUCCESS;
}
