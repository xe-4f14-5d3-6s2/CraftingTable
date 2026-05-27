#ifndef CONFIG_H
#define CONFIG_H

#define INV_SIZE 7
#define CRAFT_SIZE 3
#define MSG_LEN 50

typedef struct {
	char** argv;
	int argc;
} Args;
typedef struct {
	char* name;
	char symbol;
} Item; 

typedef struct {
	Item item;
	int quantity;
} Slot;

typedef struct {
	char* command;
	void (*function)(Args args, Slot inventory[INV_SIZE], Slot craftingtable[CRAFT_SIZE][CRAFT_SIZE], char *message);
	char* description;
} Command;

extern Slot EMPTY_SLOT;

void clear();
int overflowIndex(int index, int size);

#endif
