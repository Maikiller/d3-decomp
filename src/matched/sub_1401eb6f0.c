struct N {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void f(unsigned char a, void *x);
    char pad[0x18]; N *next; char pad2[0x418]; int type;
};
struct H { char pad[0x488]; N *head; };
void F(N *n, unsigned char a, void *x);
extern "C" void sub_1401eb6f0(H *h, unsigned char a, void *x)
{
    N *n = h->head;
    while (n) {
        N *next = n->next;
        if (n->type == 2) F(n, a, x); else n->f(a, x);
        n = next;
    }
}
