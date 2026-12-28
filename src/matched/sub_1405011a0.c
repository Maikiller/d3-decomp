#pragma code_seg(".aux")
#include <math.h>
#pragma code_seg()
typedef struct O { char p0[0x504]; float x, y; } O;
void sub_1401ece50(O*); void sub_140500f00(O*);
void sub_1405011a0(O *o) {
    float x = o->x, y = o->y;
    sub_1401ece50(o);
    if (fabsf(x - o->x) > 1e-06f || fabsf(y - o->y) > 1e-06f) sub_140500f00(o);
}
