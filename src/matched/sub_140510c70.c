typedef struct V V; typedef struct P { V *vt; } P;
struct V { void *f[33]; void (*m)(P *, void *); };
P *sub_140197de0(void *); void sub_1401ed2f0(void *, void *);
void sub_140510c70(char *a, void *b)
{
    P *p = sub_140197de0(a + 0x238);
    if (*(int *)((char *)p + 0x1cb4)) {
        sub_1401ed2f0(a, b);
        p->vt->m(p, b);
    }
}
