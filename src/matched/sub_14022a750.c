typedef struct O O;
struct V { void *pad[0x148 / 8]; void (*f148)(O *, int, int, int); };
struct O { struct V *vt; };
extern void sub_1401eacc0(O *o, int a);

void sub_14022a750(O *o, int a)
{
    if (a == 0)
        o->vt->f148(o, 0, 0, 0);
    sub_1401eacc0(o, a);
}
