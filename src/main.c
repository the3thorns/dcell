#include <stdio.h>

#include "dcell_defs.h"
#include "dcell_utils.h"

int t[] = {6, 2};

void uuid_to_tuple(int uuid) {
    int remainder = uuid;
    for (int i = 0; i < 2; i++) {
        int param = remainder / t[i]; // integer division
        remainder -= param * t[i];
    }
}

int main(int argc, char **argv) {

    struct DCellRegistry registry;

    dcell_init(&registry, 2, 2);

    print_registry(&registry);

    int tuple[] = {1, 1, 3};
    int uuid = dcell_tuple_to_uuid(&registry, 2, tuple);
    printf("UUID: %d\n", uuid);

    tuple[0] = 0; tuple[1] = 0; tuple[2] = 0;
    dcell_uuid_to_tuple(&registry, 2, uuid, tuple);

    for (int i = 0; i < 3; i++) {
        printf("tuple[%d]: %d\n", i, tuple[i]);
    }
}
