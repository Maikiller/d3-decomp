typedef struct Obj { struct VT { void *p[9]; void (*f48)(struct Obj*, int); } *vt; } Obj;
extern char *g_1416f5250;
extern char g_14161aa70[], g_14161ac80[], g_14161ae90[];
char *sub_14073f020(int);
Obj *sub_1401983c0(void*);
Obj *sub_140198140(void*);
void sub_1404e0da0(int id, int a, int b)
{
    char *g = g_1416f5250;
    int *q = *(int**)(g + 0xb80);
    char *x;
    Obj *o;
    if (*q == -1) {
        *q = a;
        (*(int**)(g + 0xb80))[1] = b;
    }
    x = sub_14073f020(id);
    if (x) x[0xe7e8] |= 8;
    o = sub_1401983c0(g_14161aa70); o->vt->f48(o, 1);
    o = sub_140198140(g_14161ac80); o->vt->f48(o, 1);
    o = sub_140198140(g_14161ae90); o->vt->f48(o, 1);
}
