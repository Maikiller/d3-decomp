#include <xmmintrin.h>
struct B { float v[6]; };
struct N { B box; char p[0x30]; N *next; };
struct O { N *n; };
static __inline float mn(float a, float b) { return a < b ? a : b; }
static __inline float mx(float a, float b) { return a > b ? a : b; }
void sub_140d12920(O *o, B *r)
{
    if (o->n) {
        *r = o->n->box;
        for (N *n = o->n->next; n; n = n->next) {
            r->v[0] = mn(n->box.v[0], r->v[0]);
            r->v[1] = mx(n->box.v[1], r->v[1]);
            r->v[2] = mn(n->box.v[2], r->v[2]);
            r->v[3] = mx(n->box.v[3], r->v[3]);
            r->v[4] = mn(n->box.v[4], r->v[4]);
            r->v[5] = mx(n->box.v[5], r->v[5]);
        }
    } else {
        *(__int64*)&r->v[0] = 0; *(__int64*)&r->v[2] = 0; *(__int64*)&r->v[4] = 0;
    }
}
