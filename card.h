#ifndef CARD_H
#define CARD_H

#include <sys/types.h>

#define BOLD   "\e[1m"
#define ITALIC "\e[3m"
#define END    "\e[0m"

typedef enum {
	HERO,
	MINION,
	SPELL,
	WEAPON,
} Type;

extern const char *type_str[];

typedef enum {
	DEATHKNIGHT,
	DEMONHUNTER,
	DRUID,
	HUNTER,
	MAGE,
	NEUTRAL,
	PALADIN,
	PRIEST,
	ROGUE,
	SHAMAN,
	WARLOCK,
	WARRIOR,
} Class;

extern const char *class_str[];

typedef enum {
	FREE,
	COMMON,
	EPIC,
	RARE,
	LEGENDARY,
} Rarity;

extern const char *rarity_str[];

typedef struct {
	unsigned id;
	char *name;
	unsigned cost;
	Type type;
	Class class;
	Rarity rarity;
	char *text;
	unsigned attack;
	unsigned health;
} CARD_T;

typedef struct {
	char *name;
	off_t offset;
} INDEX_T;

void free_card(CARD_T *card);
void free_index(INDEX_T *index);
void print_card(CARD_T *card);

#endif
