#ifndef _ITEM_H
#define _ITEM_H

#include "mob.h"
#include "room.h"
#include "terminal.h"

#define ITEM_SYMBOL '*'
#define DROP_ITEM (4u)
#define USE_ITEM  (5u)
#define DROPPED true
#define SPEC_ATTR(p_item, type) ((type *)p_item->spec_attr)
#define HAS_ARMOR(p_mob) (!!((p_mob)->gear.armor))

enum ITEMS
{
  I_potion,
  I_armor,
  ITEMS_COUNT
};

struct mob_t; /* forward declaring mob to be able to use it */

typedef struct item_t
{
  void (*use)(struct item_t **item);
  char *description;
  struct item_t *next;
  void *spec_attr;
  point_t pos;
  uint16_t type;
  uint8_t stands_on;
}item_t;

/* -------- POTIONS -------- */

typedef struct
{
  char *color;
}potion_t;

enum POTION_COLOR
{
  RED,
  BLUE,
  GREEN,
  PURPLE,
  TRANSPARENT,
  COLOR_COUNT
};


/* -------- ARMOR -------- */

typedef struct
{
  uint8_t type;
  int8_t durability;
}armor_t;

enum ARMOR_TYPE
{
  CLOTH,
  GAMBISON,
  MAIL,
  PLATE,
  ARMOR_TYPE_COUNT
};

extern item_t *item_spawn(int type);
extern item_t *item_get_list(void);
extern void item_hide(item_t it);
extern void item_show(item_t it);
extern void item_free_items(void);
extern void item_drop(item_t *restrict i, struct mob_t *restrict m);
extern void item_destroy(item_t *i);
extern void item_remove_from_list(item_t *i);
extern bool is_next_to_door(const point_t p, const room_t *r);

#endif /* _ITEM_H */
