struct B;
void sub_140175be0(void *p);
struct B {
    void *vt;
    void *data;
    __int64 a;
    __int64 cap;
    char pad[0x10];
    B();
    ~B() { *(void**)this = &vt_base; if (cap >= 0) { sub_140175be0(data); *(void* volatile*)&data = 0; } }
    static void *vt_base;
};
void sub_140523110(B *w, void *p);
void sub_140523290(B *w, int a, int b);
struct O;
static __forceinline int dir(const O *o);
struct O { char p0[0x278]; int f278; int f27c; char s280[0x208]; char s488[8]; };
static __forceinline int dir(const O *o)
{
    if (o->f278 == 1) return 1;
    if (o->f27c == 1) return 0;
    return -1;
}
void sub_140551bb0(O *o)
{
    B w;
    sub_140523110(&w, o->s488);
    sub_140523110(&w, o->s280);
    int d = -1;
    if (o->f278 == 1) d = 1;
    else if (o->f27c == 1) d = 0;
    sub_140523290(&w, d, 0);
}
