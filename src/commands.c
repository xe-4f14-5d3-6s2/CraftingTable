#include "../include/config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/items.h"

void CMDExit(Args args, Slot inventory[INV_SIZE], Slot craftingtable[CRAFT_SIZE][CRAFT_SIZE], char *message) {
	clear();
	exit(1);
}

// give <nombre> <cantidad>
void CMDGive(Args args, Slot inventory[INV_SIZE], Slot craftingtable[CRAFT_SIZE][CRAFT_SIZE], char *message) {
	char argerror[MSG_LEN] = "Uso: give <nombre> <cantidad>";
	char notfounderror[MSG_LEN] = "Ese objeto no existe.";
	char success[MSG_LEN] = "Objeto obtenido.";
	char fullinventoryerr[MSG_LEN] = "Inventario lleno.";
	if (args.argc != 3) {
		strcpy(message, argerror);
		return;
	}
	int quantity = atoi(args.argv[2]);
	char* name = args.argv[1];

	if (quantity <= 0) {
		strcpy(message, argerror);
		return;
	}
	
	Item item = {NULL};
	
	for (size_t i = 0; i < ITEMSCount; i++) {
		if (strcmp(items[i].name, name) == 0){
			item = items[i];
			break;
		}		
	}

	if (item.name == NULL) {
		strcpy(message, notfounderror);
		return;
	}

	int slot = -1;
	
	for (int i = 0; i < INV_SIZE; i++) {
		if (strcmp(inventory[i].item.name, name) == 0) {
			slot = i;
			quantity += inventory[i].quantity;
			break;
		}
	}
	if (slot == -1) {
		for (int i = 0; i < INV_SIZE; i++) {
			if (inventory[i].quantity == 0) {
				slot = i;
				break;
			}
		}
	}
	if (slot == -1) {
		strcpy(message, fullinventoryerr);
		return;
	}
	Slot newSlot = {item, quantity};
	inventory[slot] = newSlot;


	strcpy(message, success);
	return;
}

// drop <slot> <cantidad>
void CMDDrop(Args args, Slot inventory[INV_SIZE], Slot craftingtable[CRAFT_SIZE][CRAFT_SIZE], char* message) {
	char argerror[MSG_LEN] = "Uso: drop <slot> <cantidad>";
	char success[MSG_LEN] = "Objeto eliminado.";
	char objectnotfound[MSG_LEN] = "No hay nada en ese slot.";
	if (args.argc != 3) {
		strcpy(message, argerror);
		return;
	}
	
	int slot = overflowIndex(atoi(args.argv[1]) - 1, INV_SIZE);
	int quantity = atoi(args.argv[2]);
	
	if (quantity <= 0) {
		strcpy(message, argerror);
		return;
	}

	if (inventory[slot].quantity <= 0) {
		strcpy(message, objectnotfound);
		return;
	}
	
	inventory[slot].quantity -= quantity;

	inventory[slot] = inventory[slot].quantity <= 0 ? EMPTY_SLOT : inventory[slot];

	strcpy(message, success);
	return;
}

Command commands[] = {
	{"exit", CMDExit, "Salir del programa."},
	{"give", CMDGive, "Obtener un objeto a tu inventario."},
	{"drop", CMDDrop, "Elimianr un objeto de tu inventario."}
};
size_t CMDCount = sizeof(commands) / sizeof(commands[0]);
