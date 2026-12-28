typedef struct V V; typedef struct O { V *vt; } O;
struct V { void *f[41]; void (*m)(O *, int, int, int); };
extern char *g_1416f5250;
int sub_14022a020(O *o)
{
    char *a = (char *)o;
    unsigned t = *(unsigned *)(a + 0xd3c);
    if (t) {
        if (*(unsigned *)(g_1416f5250 + 0x20) < t) return 2;
        *(int *)(a + 0xd3c) = 0;
        o->vt->m(o, *(int *)(a + 0xcf4), 1, 0);
    }
    return *(int *)(a + 0xcf4);
}
