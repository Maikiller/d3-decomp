#include <string.h>
struct A{char p[0x60]; char v[12]; int x, y;};
int sub_140c9e3d0(struct A* s, void* o, int* x, int* y){ if(o) memcpy(o, s->v, 12); if(x) *x = s->x; if(y) *y = s->y; return 0; }
