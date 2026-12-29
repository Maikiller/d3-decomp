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
struct Ctx { char pad[0x20]; void *root; char pad2[8]; void *mgr; };
extern "C" Ctx *sub_14036fb10(void);
extern "C" char *sub_14010e1b0(void *);
extern "C" void sub_1402ac630(Ref *, Ref *);
struct Local : Ref { Local() { sub_1402ac630(this, this); } };
#define V(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3();
struct Sink {
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9) V(a) V(b) V(c) V(d) V(e) V(f)
    V(g) virtual void u0(); virtual void u1();
    virtual void Run(void *, const Ref &);
};
struct Obj {
    V(0) virtual void u0(); virtual void u1(); virtual void u2();
    virtual int Ready();
    void *pad;
    Sink *sink;
};
typedef void (*Fn)(Sink *, void *, const Ref &);
extern "C" void sub_1402baa10(void *unused) {
    Obj *s = (Obj *)sub_14036fb10()->root;
    if (s->Ready()) {
        Sink *k = s->sink;
        char *o = sub_14010e1b0(sub_14036fb10()->mgr);
        if (*(int *)(o + 0xc8))
            {
            Fn fn = (*(Fn **)k)[0x220 / 8];
            Local r;
            fn(k, o + 0x20, r);
        }
    }
}
