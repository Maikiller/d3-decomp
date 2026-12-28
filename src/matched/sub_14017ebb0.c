typedef struct Context Context;
struct Context { void *a, *b; Context *(*get)(int); };
extern Context *g_14146dcd8;
Context *sub_14017ebb0(int flag)
{
    Context *p = g_14146dcd8;
    if (!flag && p->get) {
        Context *q = p->get(flag);
        if (q) p = q;
    }
    return p;
}
