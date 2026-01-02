#include "arena.h"
#include <stdint.h>
#include <stdlib.h>

/*
 * PRIVATE METHODS DECLARATIONS:
 */


/*
 * PRIVATE METHODS DEFINITION:
 */

mem_arena *arena_create(u64 capacity) {
  if (capacity <= 0) {
    return NULL;
  }
  mem_arena *arena = malloc(capacity);

  return arena;
}
ARENA_STATE arena_destroy(mem_arena *arena) {
  if (!arena) {
    return ARENA_BAD;
  }
  free(arena);
  return ARENA_DESTROYED;
}
ARENA_STATE arena_push(mem_arena *arena, u64 size, void *ptr) {
  if (!arena)
    return ARENA_BAD;
  if (size <= 0) {
    ptr = NULL;
    return ARENA_OK;
  }
  u64 available_mem = arena->capacity - arena->pos;
  if (available_mem > size) {
    arena_resize(arena, arena->capacity * 2);
  }
  ptr = arena + arena->pos;
  return ARENA_OK;
}
ARENA_STATE *arena_pop(mem_arena *arena, u64 size);
ARENA_STATE arena_resize(mem_arena *arena, u64 capacity) {
  if (!arena || capacity < 0) {
    return ARENA_BAD;
  }
  if (capacity == 0) {
    arena_destroy(arena);
    return ARENA_DESTROYED;
  }
  if (capacity < arena->capacity) {
    arena->capacity = capacity;
  }
  if (capacity > arena->capacity) {
    arena = realloc(arena, capacity);
  }
  return ARENA_OK;
}

/*
 * PRIVATE METHODS DEFINITION:
 */
