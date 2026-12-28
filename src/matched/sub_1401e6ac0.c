typedef struct V V; typedef struct { V *vt; } O;
struct V { void *f[12]; void (*m)(O *, void *, void *); };
int sub_14019cd20(void *); O *sub_140197d90(void *);
void sub_1401e6ac0(char *a, void *b, void *c)
{
    if (sub_14019cd20(a + 0x238)) {
        O *o = sub_140197d90(a + 0x238);
        o->vt->m(o, b, c);
    }
}
