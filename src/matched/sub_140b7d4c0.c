struct Alloc { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void *alloc(unsigned __int64, int); };
struct T {
    int *p;
    void *a, *b;
    Alloc *al;
    int n, used, m;
    void init(unsigned count, unsigned other) {
        if (count) {
            p = (int *)al->alloc((unsigned __int64)count * 4, 0x10);
            for (unsigned i = 0; i < count; i++)
                p[i] = -1;
        }
        if (other) {
            a = al->alloc((unsigned __int64)other * 16, 0x10);
            b = al->alloc((unsigned __int64)other * 4, 0x10);
        }
        n = count;
        m = other;
        used = 0;
    }
};
extern "C" void sub_140b7d4c0(T *t, unsigned count, unsigned other) { t->init(count, other); }
