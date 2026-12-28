typedef struct O O;
struct V { void *pad[0x148 / 8]; void (*f148)(O *, int, int, int); };
struct O { struct V *vt; char pad[0xcf8]; void (*cb)(void *); };

void sub_14022a320(O *o)
{
    if (o->cb)
        o->cb((char *)o + 0x30);
    o->vt->f148(o, 0, 0, 0);
}
