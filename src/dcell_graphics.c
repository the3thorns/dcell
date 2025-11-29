#include "dcell_graphics.h"
#include "dcell_defs.h"
#include "../include/raylib.h"

static Vector2 rotate_vector(Vector2 center, Vector2 point, double sa_cos, double sa_sin) {
    double u = point.x - center.x;
    double v = point.y - center.y;

    point.x = center.x + u * sa_cos - v * sa_sin;
    point.y = center.y + u * sa_sin + v * sa_cos;
    return point;
}

static void dcellg_build_recursion(struct DCellRegistry *registry, Vector2 center, double radius, double circle_radius, int level) {

    if (level == 0) {
        return;
    }

    int *g = registry->params.g;
    double *sa_cos = registry->graphics.cos_array;
    double *sa_sin = registry->graphics.sin_array;

    Vector2 point = {center.x + radius, center.y};

    for (int i = 0; i < g[level - 1]; i++) {
        DrawCircleLinesV(point, circle_radius, RED);
        dcellg_build_recursion(registry, point, radius / 2, circle_radius / 4, level - 1);
        point = rotate_vector(center, point, sa_cos[level - 1], sa_sin[level - 1]);
    }
}

void dcellg_build(struct DCellRegistry *registry, Vector2 center, double radius, double circle_radius) {
    int max_k = registry->params.max_k;
    int *g = registry->params.g;

    double *sa_cos = registry->graphics.cos_array;
    double *sa_sin = registry->graphics.sin_array;
    Vector2 point = {center.x + radius, center.y};

    for (int i = 0; i < g[max_k -1 ]; i++) {
        DrawCircleLinesV(point, circle_radius, RED);
        dcellg_build_recursion(registry, point, circle_radius / (double)2, circle_radius / (double)4, max_k - 1);
        point = rotate_vector(center, point, sa_cos[max_k - 1], sa_sin[max_k - 1]);
    }
}

void dcellg_connect() {

}
