struct T { virtual void a0(); virtual void a1(); virtual int size(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void m(void *, char *); };
struct D { char pad[0x18]; void *src; char pad2[0x18]; T *t; char pad3[4]; int count; };
extern "C" void sub_140189640(void *, T *, int);
extern "C" void sub_1401754a0(void *, const void *, __int64);
extern "C" void sub_1401850d0(void *unused, D *d, char *dst)
{
    T *t = d->t;
    void *src = d->src;
    int n = t->size();
    int count = d->count;
    if (!src) {
        char tmp[0xc0];
        sub_140189640(tmp, t, 0);
        for (int i = 0; i < count; i++) {
            t->m(tmp, dst);
            dst += n;
        }
    } else {
        for (int i = 0; i < count; i++) {
            sub_1401754a0(dst, src, n);
            dst += n;
        }
    }
}
