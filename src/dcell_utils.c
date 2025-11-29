#include "dcell_utils.h"
#include "dcell_defs.h"

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void dcell_init(struct DCellRegistry *registry, int n, int max_k) {

    // Init params
    registry->params.n = n;
    registry->params.max_k = max_k;
    registry->params.t = (int*)malloc(sizeof(int) * (max_k + 1));
    registry->params.g = (int*)malloc(sizeof(int) * max_k);

    // Init graphics
    registry->graphics.step_angle_array = (double*) malloc(sizeof(double) * max_k);
    registry->graphics.cos_array = (double*) malloc(sizeof(double) * max_k);
    registry->graphics.sin_array = (double*) malloc(sizeof(double) * max_k);

    // Calculate params
    int t_i = n;
    int g_i = n + 1;
    for (int i = 0; i <= max_k; i++) {

        registry->params.t[i] = t_i;
        g_i = t_i + 1;
        t_i = g_i * t_i;

        if (i < max_k) {
            registry->params.g[i] = g_i;
        }
    }

    // Calculate graphics
    // Step angle is calculated and sin and cos of step angle is memoized
    for (int i = max_k - 1; i >= 0; i--) {
        double step_angle = 360 / (double)registry->params.g[i] * PI / (double)180;
        registry->graphics.cos_array[i] = cos(step_angle);
        registry->graphics.sin_array[i] = sin(step_angle);
    }
}

void dcell_free(struct DCellRegistry *registry) {
    free(registry->params.t);
    registry->params.t = NULL;
    free(registry->params.g);
    registry->params.g = NULL;
    free(registry->graphics.cos_array);
    registry->graphics.cos_array = NULL;
    free(registry->graphics.sin_array);
    registry->graphics.sin_array = NULL;
    free(registry->graphics.step_angle_array);
    registry->graphics.step_angle_array = NULL;
}

int* dcell_malloc_tuple(struct DCellRegistry *registry) {
    return (int*) malloc(sizeof(int) * (registry->params.max_k + 1));
}

void dcell_free_tuple(int *tuple) {
    free(tuple);
}

int dcell_tuple_to_uuid(struct DCellRegistry *registry, int level, int *tuple) {
    int max_k = registry->params.max_k;

    if (level > max_k) {
        return -1;
    }

    int *t = registry->params.t;
    int uuid = 0;
    for (int i = 0; i < level; i++) {
        uuid += t[i] * tuple[i + 1];
    }
    uuid += tuple[0];
    return uuid;
}

void dcell_uuid_to_tuple(struct DCellRegistry *registry, int level, int uuid, int *tuple) {
    // In this function we have to traverse the tuple from front to back

    int *t = registry->params.t;
    int remainder = uuid;
    for (int i = level; i > 0; i--) {
        int param = remainder / t[i - 1];
        remainder -= param * t[i - 1];
        tuple[i] = param;
    }
    tuple[0] = remainder;
}

int dcell_get_common_prefix(struct DCellRegistry *registry, int* src, int* dst) {
    int max_k = registry->params.max_k;

    int m = 0; // Length of the common prefix
    for (int i = max_k; i >= 0; i++) {
        if (src[i] == dst[i]) {
            m++;
        } else {
            break;
        }
    }

    return m;
}

void dcell_print_registry(struct DCellRegistry *registry) {
    printf("== REGISTRY ==\n");
    printf("\t- n: %d\n\t- max_k: %d\n", registry->params.n, registry->params.max_k);

    int max_k = registry->params.max_k;
    printf("[");
    for (int i = 0; i <= max_k; i ++) {
        printf("%d, ", registry->params.t[i]);
    }
    printf("]\n");

    printf("[");
    for (int i = 0; i < max_k; i++) {
        printf("%d, ", registry->params.g[i]);
    }
    printf("]\n");
}

void dcell_print_tuple(struct DCellRegistry *registry, int* tuple) {
    int max_k = registry->params.max_k;
    printf("[");
    for (int i = 0; i < max_k; i++) {
        printf("%d, ",tuple[i]);
    }
    printf("%d]", tuple[max_k]);
}

void dcell_print_tuple_reversed(struct DCellRegistry *registry, int* tuple) {
    int max_k = registry->params.max_k;
    printf("[");
    for (int i = max_k; i > 0; i--) {
        printf("%d, ",tuple[i]);
    }
    printf("%d]", tuple[0]);
}

void dcell_invalidate_tuple(struct DCellRegistry *registry, int* tuple) {
    int max_k = registry->params.max_k;
    for (int i = 0; i <= max_k; i++) {
        tuple[i] = -1;
    }
}
