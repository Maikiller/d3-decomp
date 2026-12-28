struct O { char p[0x80]; int f80; char p1[0x20]; int id; char p2[8]; void *b0; };
struct H { char p[0xc]; unsigned char fl; char p1[0x53]; void *h60; };
extern void *g_7657d0;
extern "C" float f_72f4d0(void *a, int k);
extern "C" H *f_6fe1c0(void *m, int k, int z);
extern "C" void f_6ff870(void *m, H **h);
extern "C" unsigned int f_189c10(void *x);
struct Ref {
    H *p;
    __forceinline Ref(int id) : p(f_6fe1c0(g_7657d0, id, 0)) {}
    __forceinline ~Ref() { f_6ff870(g_7657d0, &p); }
};
float f(void *unused, O *o, void *x)
{
    float v = f_72f4d0(o->b0, 0x80000);
    if (o->f80 == 0) {
        Ref h(o->id);
        if (!(v >= 1.0f) || (h.p->fl & 1)) {
            float w;
            v = f_72f4d0(h.p->h60, 0x10007);
            w = f_72f4d0(h.p->h60, 0x10008);
            if (w != 0.0f)
                v = (float)f_189c10(x) * 0.001f * w + v;
        }
    }
    return v;
}
