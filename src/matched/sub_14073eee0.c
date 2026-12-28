extern unsigned long g_tls;
extern __declspec(dllimport) void *TlsGetValue(unsigned long);
struct E { char p[0xe358]; int id; char q[0xe7f0 - 0xe35c]; };
struct W { char p[0x140]; char *base; };
#define cur() (**(struct W ***)TlsGetValue(g_tls))
struct E *sub_14073eee0(int id) {
    if (id != -1) {
        struct W *w = cur();
        __int64 i = 0;
        struct E *a = (struct E *)(w->base + 0x60);
        for (; i < 8; i++, a++)
            if (a->id == id) return a;
    }
    return 0;
}
