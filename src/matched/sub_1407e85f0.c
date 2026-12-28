typedef struct { float x, y, z; int w; } V;
typedef struct O O;
typedef struct {
    char p0[0x28]; void (*f28)(O*);
    char p1[0x98 - 0x30]; void (*f98)(O*, V*);
    char p2[0x108 - 0xa0]; void (*f108)(O*, V*, int, int, int);
} VT;
struct O { VT* vt; char pad[0xf4]; int fc; };
void sub_1407e85f0(O* t, V* v, int c, int d, int e)
{
    t->fc = 0;
    if (c) {
        V tmp;
        tmp.w = v->w; tmp.x = v->x; tmp.y = v->y; tmp.z = v->z;
        t->vt->f98(t, &tmp);
        t->vt->f108(t, &tmp, 1, 0, e);
    } else {
        t->vt->f108(t, v, 1, 0, e);
    }
    t->vt->f28(t);
}
