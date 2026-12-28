#include <xmmintrin.h>
struct R { float x0, y0, x1, y1; };
int f(const R* a, const R* b, R* out) {
    float x0 = a->x0 > b->x0 ? a->x0 : b->x0;
    float x1 = a->x1 < b->x1 ? a->x1 : b->x1;
    float y0 = a->y0 > b->y0 ? a->y0 : b->y0;
    float y1 = a->y1 < b->y1 ? a->y1 : b->y1;
    if (out) { out->x0 = x0; out->y0 = y0; out->x1 = x1; out->y1 = y1; }
    if (!(x0 > x1) && !(y0 > y1)) return 1;
    if (out) { out->x0 = 0; out->y0 = 0; out->x1 = 0; out->y1 = 0; }
    return 0;
}
