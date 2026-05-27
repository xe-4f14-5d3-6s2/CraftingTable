#ifndef COMMANDS_H
#define COMMANDS_H
#include "config.h"
#include <stdlib.h>

void CMDExit(Args* args, Slot inventory[INV_SIZE], Slot craftingtable[CRAFT_SIZE][CRAFT_SIZE]);

extern Command commands[];
extern size_t CMDCount;

#endif
