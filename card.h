#ifndef CARD_H
#define CARD_H

#include <sys/types.h>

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

#endif
