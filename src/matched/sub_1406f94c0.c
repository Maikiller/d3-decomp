struct V;
struct VT { void *f[0x22]; void (*fn)(void *, char *, void *, void *); };
struct V { struct VT *vt; };
struct Ent { void *p; struct V *o; int off; };
extern struct Ent *sub_140188d10(void *, int);
void sub_1406f94c0(void *a, char *b, void *c, void *d)
{
    int i = 0;
    struct Ent *e = sub_140188d10(a, 0);
    while (e->p) {
        e->o->vt->fn(e->o, b + e->off, e, d);
        i++;
        e = sub_140188d10(a, i);
    }
}
