
#ifndef SERVER_ARENA_H
#define SERVER_ARENA_H

#include "../defaults.h"
#include <stdint.h>

typedef struct arena {
  u64 capacity;
  u64 pos;

} mem_arena;

typedef enum {
  ARENA_OK = 1,
	ARENA_DESTROYED,
  ARENA_BAD = -1,
	ARENA_INVALID_PARAMETER
} ARENA_STATE;

mem_arena *arena_create(u64 capacity);
ARENA_STATE arena_destroy(mem_arena *arena);
ARENA_STATE arena_push(mem_arena *arena, u64 size, void *ptr);
ARENA_STATE *arena_pop(mem_arena *arena, u64 size);
ARENA_STATE arena_resize(mem_arena *arena, u64 capacity);

#endif
