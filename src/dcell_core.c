#include "dcell_core.h"
#include "dcell_defs.h"
#include "dcell_utils.h"

#include <stdio.h>

void dcell_build(struct DCellRegistry *registry, int* pref, int level) {
    int max_k = registry->params.max_k;
    if (level > max_k) {
        return;
    }

    // Part I
    if (level == 0) {
        for (int i = 0; i < registry->params.n; i++) {
            pref[0] = i;
            printf("PART I: Connect ");
            dcell_print_tuple_reversed(registry, pref);
            printf(" to its switch\n");
        }
        pref[0] = -1;
        return;
    }

    // Part II
    for (int i = 0; i < registry->params.g[level - 1]; i++) {
        pref[level] = i;
        dcell_build(registry, pref, level - 1);
    }

    // Part III
    for (int i = 0; i < registry->params.t[level - 1]; i++) {
        for (int j = i + 1; j < registry->params.g[level - 1]; j++) {
            int uid_1 = j - 1;
            int uid_2 = i;

            printf("\tPART III: Connect ");
            pref[level] = i;
            pref[level - 1] = uid_1;
            dcell_print_tuple_reversed(registry, pref);
            printf(" with ");
            pref[level] = j;
            pref[level - 1] = uid_2;
            dcell_print_tuple_reversed(registry, pref);
            printf("\n");
            pref[level] = -1;
            pref[level - 1] = -1;
        }
    }

    return;
}