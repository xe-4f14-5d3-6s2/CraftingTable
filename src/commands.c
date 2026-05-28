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
void CMDGive(Args args, Slot inventory[INV_SIZE], Slot craftingtable[CRAFT_SIZE][CRAFT_SIZE], char message[MSG_LEN]) {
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
void CMDDrop(Args args, Slot inventory[INV_SIZE], Slot craftingtable[CRAFT_SIZE][CRAFT_SIZE], char message[MSG_LEN]) {
	char argerror[MSG_LEN] = "Uso: drop <slot> <cantidad>";
	char success[MSG_LEN] = "Objeto eliminado.";
	char objectnotfound[MSG_LEN] = "No hay nada en ese slot.";
	if (args.argc != 3) {
		strcpy(message, argerror);
		return;
	}
	
	//int slot = overflowIndex(atoi(args.argv[1]) - 1, INV_SIZE);
	int slot = atoi(args.argv[1]) - 1;
	int quantity = atoi(args.argv[2]);
	
	if (quantity <= 0 || slot < 0) {
		strcpy(message, argerror);
		return;
	}

	slot = overflowIndex(slot, INV_SIZE);

	if (inventory[slot].quantity <= 0) {
		strcpy(message, objectnotfound);
		return;
	}
	
	inventory[slot].quantity -= quantity;

	inventory[slot] = inventory[slot].quantity <= 0 ? EMPTY_SLOT : inventory[slot];

	strcpy(message, success);
	return;
}

// set <slot> <quantity> <x> <y>
void CMDSet(Args args, Slot inventory[INV_SIZE], Slot craftingtable[CRAFT_SIZE][CRAFT_SIZE], char message[MSG_LEN]) {
	char argserror[MSG_LEN] = "Uso: set <slot> <quantity> <x> <y>.";
	char quantityerror[MSG_LEN] = "La cantidad es mayor a lo que tienes.";
	char success[MSG_LEN] = "Objeto cambiado de lugar.";
	if (args.argc != 5) {
		strcpy(message, argserror);
		return;
	}

	int slot = atoi(args.argv[1]) - 1;
	int quantity = atoi(args.argv[2]);
	int x = atoi(args.argv[3]) - 1;
	int y = atoi(args.argv[4]) - 1;
	printf("TEST\n");	
	if (quantity <= 0 || x < 0 || y < 0 || slot < 0) {
		strcpy(message, argserror);
		return;
	}

	slot = overflowIndex(slot, INV_SIZE);

	int samename = strcmp(craftingtable[y][x].item.name, inventory[slot].item.name);
	int invslotnotempty = inventory[slot].quantity > 0;
	int samenotzero = samename == 0 && invslotnotempty;
	int notsamenotzero = samename != 0 && craftingtable[y][x].quantity == 0 && invslotnotempty;
	if (samenotzero || notsamenotzero) {
		if (quantity > inventory[slot].quantity) {
			strcpy(message, quantityerror);
			return;
		}
		craftingtable[y][x].item = inventory[slot].item;
		craftingtable[y][x].quantity += quantity;
		inventory[slot].quantity -= quantity;

		if (inventory[slot].quantity <= 0) {
			inventory[slot] = EMPTY_SLOT;
		}
	} else {
		strcpy(message, argserror);
		return;
	}

	strcpy(message, success);
	return;
}

Command commands[] = {
	{"exit", CMDExit, "Salir del programa."},
	{"give", CMDGive, "Obtener un objeto a tu inventario."},
	{"drop", CMDDrop, "Eliminar un objeto de tu inventario."},
	{"set", CMDSet, "Cambiar de posición un objeto entre inventario-mesa de crafteo."}
};
size_t CMDCount = sizeof(commands) / sizeof(commands[0]);
