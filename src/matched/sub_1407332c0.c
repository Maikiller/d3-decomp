struct P { void *a; void *b; };
extern "C" void sub_1401756f0(void *, void *);
#pragma code_seg(".x")
static __forceinline void rel(void **x, void *h) { sub_1401756f0(*x, h); *x = 0; }
#pragma code_seg()
extern "C" void sub_1407332c0(void *x, unsigned char flags, P *p, void *r9, void *h)
{
    if (!(flags & 4)) { rel(&p->a, h); rel(&p->b, h); }
}
