extern "C" void *sub_140175460(unsigned __int64);
inline void *operator new(unsigned __int64 n, int) { return sub_140175460(n); }
inline void operator delete(void *, int) {}
struct sub_140519860 {
    sub_140519860(void *, void *);
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    char pad[0x28]; void *f30; char f38[0x17a0 - 0x38];
};
extern "C" void sub_1401ba4e0(void *, void *, void *);
extern "C" void *sub_140291ba0(void *out, void *a, void *b)
{
    sub_140519860 *o = new (0) sub_140519860(a, b);
    o->v17();
    sub_1401ba4e0(out, o->f30, o->f38);
    return out;
}
