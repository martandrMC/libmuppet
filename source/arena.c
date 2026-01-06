#include "arena.h"

#include <stdlib.h>
#include <string.h>

// Round up to the next highest multiple of uintptr_t
#define ROUNDUP(X) (((X) - 1) / sizeof(uintptr_t) + 1)

static arena_region_t *make_region(size_t min_region_size, size_t block_size) {
	size_t new_region_size = min_region_size;
	if(new_region_size < block_size) new_region_size = block_size;

	size_t alloc_size = ROUNDUP(sizeof(arena_region_t)) + new_region_size;
	arena_region_t *new_region = calloc(alloc_size, sizeof(uintptr_t));
	if(new_region == NULL) return NULL;

	new_region->size = new_region_size;
	return new_region;
}

void arena_init(arena_t *arena, size_t min_region_size_bytes) {
	memset(arena, 0, sizeof(arena_t));
	arena->min_region_size = ROUNDUP(min_region_size_bytes);
}

void arena_free(arena_t *arena) {
	arena_region_t *curr = arena->first;
	while(curr != NULL) {
		arena_region_t *tmp = curr;
		curr = curr->next;
		free(tmp);
	}

	arena->first = NULL;
	arena->last = NULL;
}

void *arena_alloc(arena_t *arena, size_t block_size_bytes) {
	arena_region_t *current = arena->last;
	size_t block_size = ROUNDUP(block_size_bytes);
	if(current == NULL || block_size + current->used > current->size) {
		arena_region_t *new_region = make_region(arena->min_region_size, block_size);
		if(new_region == NULL) return NULL;

		if(current != NULL) current->next = new_region;
		if(arena->first == NULL) arena->first = new_region;
		arena->last = current = new_region;
	}

	void *block = (void *) &current->data[current->used];
	arena->last_alloc_start = current->used;
	current->used += block_size;
	return block;
}

void *arena_expand(arena_t *arena, size_t block_size_bytes) {
	if(arena->last == NULL) return NULL;
	size_t block_size = ROUNDUP(block_size_bytes);
	arena_region_t *last = arena->last;

	if(block_size + arena->last_alloc_start > last->size) {
		arena_region_t *new_region = make_region(arena->min_region_size, block_size);
		if(new_region == NULL) return NULL;

		memcpy(&new_region->data[0], &last->data[arena->last_alloc_start],
			(last->used - arena->last_alloc_start) * sizeof(uintptr_t));

		arena->last = last->next = new_region;
		arena->last->used = block_size;
		arena->last_alloc_start = 0;
		return &new_region->data[0];
	} else {
		last->used = block_size + arena->last_alloc_start;
		return &last->data[arena->last_alloc_start];
	}
}
