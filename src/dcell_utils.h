#ifndef DCELL_UTILS_H
#define DCELL_UTILS_H

#include "dcell_defs.h"

void dcell_init(struct DCellRegistry *registry, int n, int max_k);

/**
 * The level arg must be lower than max_k
 */
int dcell_tuple_to_uuid(struct DCellRegistry *registry, int level, int *tuple);

/**
 * The function assumes that the tuple has the right length
 */
void dcell_uuid_to_tuple(struct DCellRegistry *registry, int level, int uuid, int *tuple);

void print_registry(struct DCellRegistry *registry);

#endif
