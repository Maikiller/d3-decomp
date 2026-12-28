extern "C" void *sub_140175c00(int, int, const char *, int);
extern "C" void sub_140175be0(void *);
struct VT { void (*fn)(void *, const void *, int); };
struct Base { Base(const Base &o) { sub_140992420(this, &o); } ~Base() { sub_140992ab0(this); } char d[0x40];
    static void sub_140992420(void *, const void *); static void sub_140992ab0(void *); };
struct Func { void *a; VT *vt; char s[0x10];
    __forceinline Func(const Func &o) { void (*f)(void *, const void *, int) = o.vt->fn; f(s, o.s, 0x1); a = o.a; vt = o.vt; }
    __forceinline ~Func() { void (*f)(void *, const void *, int) = vt->fn; f(s, 0, 0); } };
struct T : Base { Func f; };
inline void *operator new(unsigned __int64, void *p) { return p; }
void sub_140e22c30(T **self, T **other, int op) {
    switch (op) {
    case 0: {
        T *p = *self;
        p->~T();
        sub_140175be0(p);
        break;
    }
    case 1:
        {
        void *mem = sub_140175c00(0x60, 0x8, "D:\\BuildServer-Dev\\1\\work\\code\\branches\\2_8_0\\build\\package_cache\\blz\\3.13.7\\include\\blz\\internal\\func_poly_impl.h", 0xc4);
        const T &src = **other;
        *self = new (mem) T(src);
        }
        break;
    case 2:
        *self = *other;
        break;
    case 3:
        *other = *self;
        break;
    }
}
