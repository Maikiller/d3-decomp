extern "C" int sub_140120230(void *);
extern "C" void sub_140175470(void *);
struct Ctl {
    char d0[0x8];
    void (*del)(void *);
};
struct SP {
    Ctl *p;
    void *x;
    ~SP()
    {
        if (p) {
            if (!sub_140120230((char *)p + 0x10)) {
                Ctl *q = p;
                q->del((char *)q + 0x18);
                sub_140175470(q);
            }
            p = 0;
        }
    }
};
extern "C" void sub_1401bc220(void *, SP *);
extern "C" void sub_1402a74c0(void *);
struct V { virtual void v0(); virtual void v1(); };
void sub_1402a3c00(V *self, SP sp)
{
    self->v1();
    sub_1401bc220((char *)self + 0xa8, &sp);
    sub_1402a74c0(self);
}
