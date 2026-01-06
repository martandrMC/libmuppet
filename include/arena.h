#ifndef MUPPET_ARENA_H
#define MUPPET_ARENA_H

#include <stddef.h>
#include <stdint.h>

typedef struct arena_region {
	struct arena_region *next;
	size_t used, size;
	uintptr_t data[];
} arena_region_t;

typedef struct arena_header {
	size_t min_region_size;
	size_t last_alloc_start;
	arena_region_t *first;
	arena_region_t *last;
} arena_t;

void arena_init(arena_t *arena, size_t min_region_size_bytes);
void arena_free(arena_t *arena);

void *arena_alloc(arena_t *arena, size_t block_size_bytes);
void *arena_expand(arena_t *arena, size_t block_size_bytes);

#endif
