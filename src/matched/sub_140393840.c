typedef struct Snd Snd;
typedef struct { void (**vt)(Snd *, void *, int, int); } V;
struct Snd { V v; };
typedef struct { char p0[0x110]; __int64 h110; char p1[8]; __int64 h120; int i128; char p2[0x564]; void *tex; } Src;
typedef struct { char p[0x220]; Src *src; char q[0x10]; } Item;
typedef struct { int i; char p[0x1c]; Item *items; } Arr;
typedef struct { char p0[0x2e0]; void *tex; int i2e8; int pad; __int64 h2f0; char p1[8]; int i300; char p2[0x604]; Snd *s; char p3[0x2a58]; __int64 h3368; char p4[0x30a0 - 0x3370 + 0x3000]; } Slot0;
typedef struct Obj { int (**vt)(struct Obj *); } Obj;
void f(Obj *o, Arr *a, int idx)
{
    char *s = (char *)o + (__int64)o->vt[0x330 / 8](o) * 0x30a0;
    Item *it = &a->items[idx];
    void *tex = it->src->tex;
    if (tex && tex != *(void **)(s + 0x2e0)) {
        Snd *snd;
        *(void **)(s + 0x2e0) = tex;
        *(int *)(s + 0x2e8) = it->src->i128;
        *(__int64 *)(s + 0x2f0) = it->src->h120;
        *(int *)(s + 0x300) = a->i;
        *(__int64 *)(s + 0x3368) = it->src->h110;
        snd = *(Snd **)(s + 0x908);
        snd->v.vt[0x58 / 8](snd, tex, 0, 0);
    }
}
