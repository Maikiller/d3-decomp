extern "C" void sub_140175470(void *);
extern "C" int sub_140120230(void *);
struct Block {
    void *pad;
    void (*destroy)(void *);
    int refs;
    int pad2;
    char obj[1];
};
struct Ref {
    Block *p;
    ~Ref() noexcept(false) {
        if (p) {
            if (!sub_140120230(&p->refs)) {
                Block *b = p;
                b->destroy(b->obj);
                sub_140175470(b);
            }
            p = 0;
        }
    }
};
struct Ctx { char pad[0x20]; void *root; };
extern "C" Ctx *sub_14036fb10(void);
extern "C" char *sub_1402ea9d0(void);
struct Item;
Ref sub_1402e3590(void *const &);
struct Sink {
#define V(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3();
    V(0) V(1) V(2) V(3) V(4) virtual void u0(); virtual void u1(); virtual void u2();
    virtual void Run(void *, const Ref &);
};
typedef void (*Fn)(Sink *, void *, const Ref &);
extern "C" void sub_1402e7dc0(void *) {
    Sink *s = *(Sink **)((char *)sub_14036fb10()->root + 0x138);
    if (s) {
        char *o = sub_1402ea9d0();
        if (o)
        {
            Fn fn = (*(Fn **)s)[0xc0 / 8];
            Ref r = sub_1402e3590(*(Item **)(o + 0xc8));
            fn(s, *(void **)(o + 0xc8), r);
        }
    }
}
