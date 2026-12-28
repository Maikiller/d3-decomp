typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
extern "C" void sub_140175470(void *, u64);
#pragma code_seg(".x")
struct T {
    char d[0x40];
    T(int, int);
    ~T();
    static void *operator new(u64 n) { return sub_140175460(n); }
    static void operator delete(void *p, u64 n) { sub_140175470(p, n); }
};
#pragma code_seg()
struct C { char pad[0x78]; int f78; };
extern "C" void sub_140151b40(C *, int);
#pragma code_seg(".x")
extern "C" __declspec(noinline) int sub_14014ed10(void) { return 0x40; }
#pragma code_seg()
struct O;
extern "C" bool sub_14014ced0(O *, void *, int, int);
extern "C" void sub_140140e10(void *);
struct O { char pad[0x288]; C *c; T *t; char pad2[0x18]; char f2b0[8]; };
extern "C" void sub_14014b270(O *o, void *p, int n, unsigned char flag)
{
    C *c = o->c;
    if (c) {
        int a = c->f78;
        int b = sub_14014ed10();
        sub_140151b40(c, b);
        o->t = new T(a, b);
        if (sub_14014ced0(o, p, b, n)) {
            if (flag)
                sub_140140e10(o->f2b0);
        } else {
            delete o->t;
            o->t = 0;
        }
    }
}
