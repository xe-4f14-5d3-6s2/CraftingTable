#include "../include/config.h"
#include <stdio.h>

Slot EMPTY_SLOT = {{" ", ' '}, 0};

void clear() {
	printf("\033[2J");
}

int overflowIndex(int index, int size) {
	return index >= size ? index % size : index < 0 ? (index % size) + size : index;
}
