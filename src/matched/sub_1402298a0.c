typedef struct V V; typedef struct P { V *vt; } P;
struct V { void *f[9]; void (*m)(P *, int); };
void **sub_1401ba3b0(void); P *sub_140197f10(void *); void sub_1401ea1f0(void *, void *);
void sub_1402298a0(char *a)
{
    if (*(void **)(a + 0xa90) != *sub_1401ba3b0()) {
        P *p = sub_140197f10(a + 0xa90);
        p->vt->m(p, *(int *)(a + 0xa88) == 0);
        sub_1401ea1f0(a, a + 0xa90);
    }
}
