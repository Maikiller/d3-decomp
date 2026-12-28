typedef struct V V; typedef struct { V *vt; } O;
struct V { void *f[9]; void (*m)(O *, int); };
void sub_14022a750(void *, int);
void sub_14050ebc0(char *a, int b)
{
    O *o = *(O **)(a + 0x11b0);
    if (o) o->vt->m(o, b);
    sub_14022a750(a, b);
    if (!b) {
        O *p = *(O **)(a + 0x11b8);
        if (p) p->vt->m(p, 0);
    }
}
