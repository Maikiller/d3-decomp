struct Str { char b[0x18]; Str(const char *s); Str(const Str &o); ~Str(); void set(const char *s); };
struct O { char p[0xa4]; int id; };
struct H { char p[0x10]; int type; char p1[0x4c]; void *h60; };
extern void *g_7657d0;
extern "C" H *f_6fe1c0(void *m, int k, int z);
extern "C" void f_6ff870(void *m, H **h);
extern "C" void f_72f650(void *a, int k);
extern "C" const char *f_189b20(int t, const char *f);
struct Ref {
    H *p;
    __forceinline Ref(int id) : p(f_6fe1c0(g_7657d0, id, 0)) {}
    ~Ref();
};
struct C { Str Def(); Str get(O *o); };
Str C::get(O *o)
{
    if (!o)
        return Def();
    Ref h(o->id);
    Str s("");
    const char *fmt;
    int type = h.p->type;
    if (type == 2) {
        f_72f650(h.p->h60, 0x10301);
        fmt = "A";
    } else
        fmt = "B";
    s.set(f_189b20(type, fmt));
    return s;
}
#pragma code_seg(".text$zz")
Ref::~Ref() { f_6ff870(g_7657d0, &p); }
