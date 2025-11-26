#ifndef DCELL_UTILS_H
#define DCELL_UTILS_H

#include "dcell_defs.h"

void dcell_init(struct DCellRegistry *registry, int n, int max_k);

void dcell_free(struct DCellRegistry *registry);

int* dcell_malloc_tuple(struct DCellRegistry *registry);

void dcell_free_tuple(int *tuple);

/**
 * The level arg must be lower than max_k
 */
int dcell_tuple_to_uuid(struct DCellRegistry *registry, int level, int *tuple);

/**
 * The function assumes that the tuple has the right length
 */
void dcell_uuid_to_tuple(struct DCellRegistry *registry, int level, int uuid, int *tuple);

int dcell_get_common_prefix(struct DCellRegistry *registry, int* src, int* dst);

void dcell_print_registry(struct DCellRegistry *registry);

/**
 * @arg int max_k: Max depth level. Tuples have length of max_k + 1
 * @arg int *tuple: Pointer to a tuple
 */
void dcell_print_tuple(struct DCellRegistry *registry, int* tuple);


/**
 * The same as print_tuple but its elements are displayed in reverse
 */
void dcell_print_tuple_reversed(struct DCellRegistry *registry, int* tuple);

/**
 * Sets all the elements of a tuple to -1
 */
void dcell_invalidate_tuple(struct DCellRegistry *registry, int* tuple);

#endif
