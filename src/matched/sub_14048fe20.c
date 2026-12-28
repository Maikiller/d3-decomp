typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
extern "C" void sub_140175be0(void *p) throw();
void sub_140175470(void *p, u64 n);
struct It { virtual void del(int f); };
struct __declspec(code_seg(".text$zz")) Arr {
    It **p; u64 n; i64 cap;
    __forceinline ~Arr() { if (cap >= 0) { sub_140175be0(p); *(It **volatile *)&p = 0; } }
};
struct Base {
    char pad[0x20]; Arr a;
    __forceinline __declspec(code_seg(".text$zz")) void operator delete(void *p, size_t n) { sub_140175470(p, n); }
    virtual __forceinline __declspec(code_seg(".text$zz")) ~Base()
    {
        u32 i;
        for (i = 0; i < a.n; i++) {
            It *o = a.p[i];
            if (o) o->del(5);
            a.p[i] = 0;
        }
        a.n = 0;
    }
    __declspec(code_seg(".text$zz")) Base();
};
Base::Base() {}
