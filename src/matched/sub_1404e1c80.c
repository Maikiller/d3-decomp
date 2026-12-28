__declspec(dllimport) void *__stdcall TlsGetValue(unsigned long);
struct O { char p0[0x88]; int uid; char p1[0xe0-0x8c]; float spd; char p2[0xf0-0xe4]; int map; char p3[0x1b8-0xf4]; int px, py; float pz; };
struct Mgr { O *Find(int); };
struct W { char p[0xa20]; Mgr *mgr; };
struct S { virtual void v0(); char p[0x1d8-8]; int id; };
struct P { int x, y; float z; int map; };
extern W *volatile g_1416f5250;
extern int g_1413efe10, g_1413efe14;
extern unsigned long g_141707b10;
void *sub_1401c47b0(void *, int);
__forceinline O *self_(S *s) { W *w = g_1416f5250; int id = s->id; if (id == g_1413efe10) id = g_1413efe14; return w->mgr->Find(id); }
__forceinline char *unit_(int uid)
{
    if (uid != -1) {
        void **c = *(void ***)(*(char **)(*(char **)TlsGetValue(g_141707b10)) + 0x198);
        if (c) return (char *)sub_1401c47b0(*c, uid);
    }
    return 0;
}
float sub_1404e1c80(S *s, int flag)
{
    O *o = self_(s);
    char *u = unit_(o->uid);
    float v;
    if (u) {
        if (u[0x2d5] == 1) v = *(float *)(u + 0x2f0);
        else v = *(float *)(u + 0x108);
    } else v = o->spd;
    if (flag) v *= *(float *)((char *)s + 0x20);
    return v;
}
