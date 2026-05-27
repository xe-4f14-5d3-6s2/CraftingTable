#include "../include/config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/items.h"

void CMDExit(Args args, Slot inventory[INV_SIZE], Slot craftingtable[CRAFT_SIZE][CRAFT_SIZE], char *message) {
	clear();
	exit(1);
}

void CMDGive(Args args, Slot inventory[INV_SIZE], Slot craftingtable[CRAFT_SIZE][CRAFT_SIZE], char *message) {
	char argerror[MSG_LEN] = "Uso: give <nombre> <cantidad>";
	char notfounderror[MSG_LEN] = "Ese objeto no existe.";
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
	
	Item* item = NULL;
	
	for (size_t i = 0; i < ITEMSCount; i++) {
		if (strcmp(items[i].name, name) == 0){
			item = &items[i];
			break;
		}		
	}

	if (item == NULL) {
		strcpy(message, notfounderror);
		return;
	}

	int *slot = NULL;
	

	for (int i = 0; i < INV_SIZE; i++) {
		
		if (strcmp(inventory[i].item.name, name) == 0) {
			slot = &i;
			quantity += inventory[i].quantity;
			break;
		}
	}
	if (slot == NULL) {
		for (int i = 0; i < INV_SIZE; i++) {
			if (inventory[i].quantity == 0) {
				slot = &i;
				break;
			}
		}
	}
	Slot newSlot = {*item, quantity};
	inventory[*slot] = newSlot;


	strcpy(message, "Objeto recibido");
}

Command commands[] = {
	{"exit", CMDExit, "Salir del programa."},
	{"give", CMDGive, "Obtener un objeto."}

};
size_t CMDCount = sizeof(commands) / sizeof(commands[0]);
