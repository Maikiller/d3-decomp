#include <xmmintrin.h>
extern float F(int);
extern float G(void *, int);
struct C { char p[0x10]; int x, y, z; };
struct R { int x, y, z; float w; };
void sub_1408f9030(void *a, char *b, struct C *c, struct R *out)
{
    float s = F(*(int *)(b + 0xa4));
    s *= G(*(void **)(b + 0xb0), 0x80300);
    out->x = c->x;
    out->y = c->y;
    out->z = c->z;
    out->w = s;
}
