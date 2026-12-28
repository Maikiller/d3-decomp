struct E { void *p; struct V **o; int off; };
struct VT { void *f[0x18]; void (*fn)(void *, char *, void *, void *); };
struct V { struct VT *vt; };
struct Ent { void *p; struct V *o; int off; };
extern struct Ent *sub_140188d10(void *, int);
void sub_1406f6740(void *a, char *b, void *c)
{
    int i = 0;
    struct Ent *e = sub_140188d10(a, 0);
    while (e->p) {
        e->o->vt->fn(e->o, b + e->off, c, e);
        i++;
        e = sub_140188d10(a, i);
    }
}
