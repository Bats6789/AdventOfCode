/*
 * Name: Part1.c
 * Auth: Blake Wingard - bats23456789@gmail.com
 * Desc: Part 1 for day 1 of AOC.
 * Vers: 1.0.0 12/01/2025 CBW - Original code.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <inttypes.h>

typedef struct node_t {
	int id;
	unsigned count;
} node_t;

typedef struct array_t {
	node_t *nodes;
	size_t sz;
	size_t count;
} array_t;

typedef struct search_t {
	node_t node;
	ssize_t index;
} search_t;

array_t create_array(size_t sz);
size_t append_node_array(array_t *array, node_t node);
search_t get_node_by_index(array_t array, size_t index);
search_t get_node_by_fun(array_t array, node_t node, bool (*match)(node_t, node_t));
void update_node_at_index(array_t array, node_t node, size_t index);
void free_array(array_t *array);
void sort_array(array_t array, int (*cmp)(const void *, const void *));
bool match(node_t n1, node_t n2);
int cmp_node_count_asc(const void *node_1, const void *node_2);
int cmp_node_count_dec(const void *node_1, const void *node_2);

int main(int argc, char **argv) {
    FILE *file;
	int num;
	node_t node, tmp = {0, 1};
	search_t search;
	array_t array;
	ssize_t index;
	int64_t prod = 1;

    if (argc < 2) {
        fprintf(stderr, "ERROR: Not enough inputs\n");
        return EXIT_FAILURE;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "ERROR: can not open %s\n", argv[1]);
        return EXIT_FAILURE;
    }

	array = create_array(100);

	while (fscanf(file, "%d", &num) != EOF) {
		tmp.id = num;
		search = get_node_by_fun(array, tmp, match);

		node = search.node;
		index = search.index;

		if (search.index == -1) {
			if (append_node_array(&array, tmp) == 0) {
				perror("appending node");
				exit(EXIT_FAILURE);
			}
		} else {
			node.count += 1;
			update_node_at_index(array, node, index);
		}
	}


	sort_array(array, cmp_node_count_dec);

	for (size_t i = 0; i < 3; ++i) {
		search = get_node_by_index(array, i);
		prod *= search.node.id;
	}

	printf("%" PRId64 "\n", prod);

    return EXIT_SUCCESS;
}

array_t create_array(size_t sz) {
	array_t array = {NULL, 0, 0};

	array.nodes = calloc(sz, sizeof(*array.nodes));
	array.sz = sz;

	return array;
}

size_t append_node_array(array_t *array, node_t node) {
	if (array == NULL || array->nodes == NULL) {
		return 0;
	}

	if (array->count == array->sz) {
		array->sz *= 2;
		array->nodes = realloc(array->nodes, array->sz * sizeof(*array->nodes));
		
		if (array->nodes == NULL) {
			array->sz = 0;
			array->count = 0;
		}
	}

	array->nodes[array->count++] = node;

	return array->count;
}

search_t get_node_by_index(array_t array, size_t index) {
	if (array.nodes == NULL || array.sz == 0 || array.count == 0 || index >= array.count) {
		return (search_t){{-1, 0}, -1};
	}

	return (search_t){array.nodes[index], index};
}

search_t get_node_by_fun(array_t array, node_t node, bool (*match)(node_t, node_t)) {
	if (array.nodes == NULL || array.sz == 0 || array.count == 0 || match == NULL) {
		return (search_t){{-1, 0}, -1};
	}

	for (size_t i = 0; i < array.count; ++i) {
		if (match(node, array.nodes[i])) {
			return (search_t){array.nodes[i], i};
		}
	}

	return (search_t){{-1, 0}, -1};
}

void free_array(array_t *array) {
	if (array != NULL) {
		if (array->nodes != NULL) {
			free(array->nodes);
			array->nodes = NULL;
		}
		array->sz = 0;
		array->count = 0;
	}
}

void sort_array(array_t array, int (*cmp)(const void *, const void *)) {
	if (array.nodes != NULL && array.count > 0 && array.sz > 0) {
		qsort(array.nodes, array.count, sizeof(*array.nodes), cmp);
	}
}

bool match(node_t n1, node_t n2) {
	return n1.id == n2.id;
}

int cmp_node_count_asc(const void *node_1, const void *node_2) {
	node_t n1 = *(node_t *)node_1;
	node_t n2 = *(node_t *)node_2;

	return n1.count - n2.count;
}

int cmp_node_count_dec(const void *node_1, const void *node_2) {
	node_t n1 = *(node_t *)node_1;
	node_t n2 = *(node_t *)node_2;

	return n2.count - n1.count;
}

void update_node_at_index(array_t array, node_t node, size_t index) {
	if (array.nodes == NULL || array.sz == 0 || array.count == 0 || index >= array.count) {
		return ;
	}

	array.nodes[index] = node;
}
