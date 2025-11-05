#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "card.h"

const char *type_str[] = {
	"Hero",
	"Minion",
	"Spell",
	"Weapon",
};

const char *class_str[] = {
	"Deathknight",
	"Demonhunter",
	"Druid",
	"Hunter",
	"Mage",
	"Neutral",
	"Paladin",
	"Priest",
	"Rogue",
	"Shaman",
	"Warlock",
	"Warrior",
};

const char *rarity_str[] = {
	"Free",
	"Common",
	"Epic",
	"Rare",
	"Legendary",
};

/*
 * This short function simply frees both fields
 * and then the card itself
 */
void free_card(CARD_T *card) {
	// Name and Text are both alloc'd and need to be freed
	free(card->name);
	free(card->text);
	free(card);
}

// Frees an INDEX_T* fully.
void free_index(INDEX_T *index) {
	free(index->name);
	free(index);
}

/*
 * Because getting the card class centered is such
 * a chore, you can have this function for free :)
 */
void print_card(CARD_T *card) {
	printf("%-29s %2d\n", card->name, card->cost);
	unsigned length = 15 - strlen(class_str[card->class]);
	unsigned remainder = length % 2;
	unsigned margins = length / 2;
	unsigned left = 0;
	unsigned right = 0;
	if (remainder) {
		left = margins + 2;
		right = margins - 1;
	} else {
		left = margins + 1;
		right = margins - 1;
	}
	printf("%-6s %*s%s%*s %9s\n", type_str[card->type], left, "", class_str[card->class], right, "", rarity_str[card->rarity]);
	printf("--------------------------------\n");
	printf("%s\n", card->text);
	printf("--------------------------------\n");
	printf("%-16d%16d\n\n", card->attack, card->health);
}