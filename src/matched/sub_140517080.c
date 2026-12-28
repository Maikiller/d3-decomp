typedef __int64 i64; typedef unsigned __int64 u64; typedef unsigned char u8; typedef unsigned int u32;
void sub_140562500(int a);
void *sub_1401ba830(void *a, int b);
__declspec(dllimport) void **TlsGetValue(u32 i);
void *sub_1401c47b0(void *a, int b);
u32 sub_140701fe0(int a);
void sub_14073b4a0(void *a, u32 b);
extern char *g_1416f5250;
extern int g_1413efe10, g_1413efe14;
extern u32 g_141707b10;
void sub_140517080(char *o)
{
    int id; void *m, *r; int h; void **t;
    sub_140562500(*(int *)(o + 0xc68));
    id = *(int *)(o + 0xc68);
    if (id == -1) return;
    m = *(void **)(g_1416f5250 + 0xa20);
    if (!m) return;
    r = sub_1401ba830(m, id == g_1413efe10 ? g_1413efe14 : id);
    if (!r) return;
    h = *(int *)((char *)r + 0x88);
    if (h == -1) return;
    t = TlsGetValue(g_141707b10);
    t = *(void ***)(*(char **)*t + 0x198);
    if (!t) return;
    r = sub_1401c47b0(*t, h);
    if (!r) return;
    sub_14073b4a0(r, sub_140701fe0(0x16a));
}
