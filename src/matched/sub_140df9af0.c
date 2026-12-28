extern "C" void *sub_140175c00(int, int, const char *, int);
extern "C" void sub_140175be0(void *);
extern "C" void sub_140efde40(void *, const void *);
extern "C" void sub_140efe770(void *);
extern "C" void sub_140934650(void *, const void *);
extern "C" void sub_1409353b0(void *);
typedef void (*Fn)(void *, const void *, int);
struct VT { Fn fn; };
struct Func { void *a; VT *vt; char s[0x10];
    __forceinline Func(const Func &o) { Fn f = o.vt->fn; f(s, o.s, 0x1); a = o.a; vt = o.vt; }
    __forceinline ~Func() { Fn f = vt->fn; f(s, 0, 0); } };
struct M1 { __forceinline M1(const M1 &o) { sub_140efde40(this, &o); } __forceinline ~M1() { sub_140efe770(this); } char d[0x38]; };
struct M2 { __forceinline M2(const M2 &o) { sub_140934650(this, &o); } __forceinline ~M2() { sub_1409353b0(this); } char d[0x30]; };
struct W { Func f; M1 m1; M2 m2; void *last; };
struct T { void *x; W w; };
inline void *operator new(unsigned __int64, void *p) { return p; }
void sub_140df9af0(T **self, T **other, int op) {
    switch (op) {
    case 0: {
        T *p = *self;
        p->~T();
        sub_140175be0(p);
        break;
    }
    case 1: {
        void *mem = sub_140175c00(0x98, 0x8, "D:\\BuildServer-Dev\\1\\work\\code\\branches\\2_8_0\\build\\package_cache\\blz\\3.13.7\\include\\blz\\internal\\func_poly_impl.h", 0xc4);
        const T &src = **other;
        *self = new (mem) T(src);
        break;
    }
    case 2:
        *self = *other;
        break;
    case 3:
        *other = *self;
        break;
    }
}
