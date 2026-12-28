typedef struct V V; typedef struct { V *vt; } O;
struct V { int (*qi)(O *, const void *, O **); void *addref; unsigned (*rel)(O *); void *f3, *f4, *f5; void (*m)(O *, int, void **); };
extern O *g_1416dcae0; extern const char g_141065ba8[];
void *sub_14058eac0(int id)
{
    void *r = 0;
    O *o;
    if (g_1416dcae0->vt->qi(g_1416dcae0, g_141065ba8, &o) >= 0) {
        o->vt->m(o, id, &r);
        o->vt->rel(o);
    }
    return r;
}
