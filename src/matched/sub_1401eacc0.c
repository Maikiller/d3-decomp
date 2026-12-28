typedef struct V V; typedef struct O { V *vt; } O;
struct V { void *f0, *f1; void **(*g)(O *); };
void sub_1401e6bd0(O *, int); void **sub_1401ba3b0(void); void sub_14019c780(void **);
void sub_1401eacc0(O *s, int a)
{
    unsigned char f = *((unsigned char *)s + 0x18);
    sub_1401e6bd0(s, a);
    if (a && !(f & 4)) {
        void **p = s->vt->g(s);
        if (*p != *sub_1401ba3b0()) sub_14019c780(p);
    }
}
