#include "../include/config.h"
#include <stdio.h>

Slot EMPTY_SLOT = {{" ", ' '}, 0};

void clear() {
	printf("\033[2J");
}
