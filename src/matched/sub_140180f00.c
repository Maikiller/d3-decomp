typedef unsigned __int64 u64;
struct A {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void free_(void *p);
    virtual void v4(); virtual void v5(); virtual int owns(void *p);
};
struct Blk { char p[0x18]; u64 flags; };
struct H : A {
    char p0[0x10];
    u64 used;
    char p1[0x38];
    A *next;
    char p2[8];
    Blk *top;
    void sub_140180de0();
    void sub_1401808b0(Blk *b);
    void sub_1401818e0();
};
void sub_140180f00(H *h, char *p)
{
    if (!p) return;
    if (h->next && h->next->owns(p)) {
        h->next->free_(p);
        return;
    }
    if (h->owns(p)) {
        Blk *b = (Blk*)(p - 0x20);
        if (b != h->top) {
            h->sub_140180de0();
            if (b->flags & 1) {
                h->used -= (b->flags &= ~1ui64) >> 1;
                h->sub_1401808b0(b);
            }
            h->sub_1401818e0();
        }
    }
}
