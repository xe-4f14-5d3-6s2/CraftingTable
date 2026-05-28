#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "include/config.h"
#include "include/commands.h"

char* input() {
	char* text = malloc(1);
	if (!text) exit(1);
	size_t size = 0;
	size_t capacity = 0;
	int character;

	while ((character = getchar()) != '\n' && character != EOF) {
		if (size + 1 >= capacity) {
			capacity = capacity == 0 ? 16 : capacity * 2;
			char* new = realloc(text, capacity);
			if (!new) {
				free(text);
				exit(1);
			}
			text = new;
		}
		text[size++] = character;
	}
	
	if (size == 0) {
		text = malloc(1);
		text[0] = '\0';
	} else {
		text[size] = '\0';
		text = realloc(text, size+1);
	}

	return text;
}

Args splitArgs(char* texto, const char* sep) {
	Args args = {NULL, 0};

	char* token = strtok(texto, sep);
	while (token != NULL) {
		args.argv = realloc(args.argv, (args.argc + 1) * sizeof(char *));
		args.argv[args.argc] = malloc(strlen(token) + 1);
		strcpy(args.argv[args.argc], token);
		args.argc++;
		token = strtok(NULL, sep);
	}

	return args;
}

int main(){
	char message[MSG_LEN] = " ";

	Slot inventory[INV_SIZE];
	Slot craftingtable[CRAFT_SIZE][CRAFT_SIZE];
	for (int i = 0; i < INV_SIZE; i++) {
		inventory[i] = EMPTY_SLOT;
	}
	for (int i = 0; i < CRAFT_SIZE; i++) {
		for (int j = 0; j < CRAFT_SIZE; j++) {
			craftingtable[i][j] = EMPTY_SLOT;
		}
	}

	while (1) {
//		clear();
		printf("Crafting Table\n\n");
		for (int i = 0; i < CRAFT_SIZE; i++) {
			for (int j = 0; j < CRAFT_SIZE; j++) {
				printf("|%c", craftingtable[i][j].item.symbol);
			}
			printf("|  ");
			for (int j = 0; j < CRAFT_SIZE; j++) {
				printf("|%d", craftingtable[i][j].quantity);
			}
			printf("|\n");
		}
		printf("\n\n");
		
		for (int i = 0; i < INV_SIZE; i++) {
			printf("|%c|", inventory[i].item.symbol);
		}
		printf("\n");
		for (int i = 0; i < INV_SIZE; i++) {
			printf("|%d|", inventory[i].quantity);
		}
		printf("\n%s\n> ", message);
		char* command = input();
		
		Args args = splitArgs(command, " ");
		
		int commandFound = 0;
		
		if (args.argc <=0) {
			continue;
		}

		for (size_t i = 0; i < CMDCount; i++){
			if (strcmp(args.argv[0], commands[i].command) == 0){
				commands[i].function(args, inventory, craftingtable, message);
				commandFound = 1;
			}
		}

		strcpy(message, commandFound == 0 ? "Comando desconocido." : message);
		free(command);
	}
	return 1;
}
