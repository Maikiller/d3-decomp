typedef unsigned __int64 u64;
typedef unsigned int u32;
int sub_140af83c0(u32 v);
int sub_140af8400(const void* s);
int sub_140b01e10(void* u);
void* sub_1401bf7c0(void* r, int i);
int sub_1408e9470(void* s);
int sub_14078de80(void* s);
extern char* g_def;
#define P(b, o) (*(char**)((char*)(b) + (o)))
inline bool hb(char* m, int i) { return (*(u32*)(m + 0x10) & (1u << (i % 32))) != 0; }
inline int vs(u32 v) { if (v < 0x80) return 1; return sub_140af83c0(v); }
inline int is(int v) { if (v < 0) return 10; return vs((u32)v); }
inline int ss(char* s) { return vs(*(u32*)(s + 8)) + *(int*)(s + 8); }
inline void* get(void* r, int i) { return sub_1401bf7c0(r, i); }
inline int ms_1408e9470(void* p) { int n = sub_1408e9470(p); return vs(n) + n; }
inline int ms_14078de80(void* p) { int n = sub_14078de80(p); return vs(n) + n; }
int sub_1408e98c0(char* m)
{
    int total = 0;
    int i;
    if (*(u32*)(m + 0x10) & 0xff) {
        if (hb(m, 0)) total += 1 + sub_140af8400(P(m, 0x18));
        if (hb(m, 1)) total += 1 + sub_140af8400(P(m, 0x20));
        if (hb(m, 2)) total += 1 + ms_1408e9470(P(m, 0x28) ? P(m, 0x28) : P(g_def, 0x28));
        if (hb(m, 3)) total += 1 + ms_1408e9470(P(m, 0x30) ? P(m, 0x30) : P(g_def, 0x30));
        if (hb(m, 4)) total += 1 + ms_1408e9470(P(m, 0x38) ? P(m, 0x38) : P(g_def, 0x38));
        if (hb(m, 5)) total += 1 + sub_140af8400(P(m, 0x40));
        if (hb(m, 6)) total += 1 + vs(*(u32*)(m + 0x48));
        if (hb(m, 7)) total += 5;
    }
    if (*(u32*)(m + 0x10) & 0xff00) {
        if (hb(m, 8)) total += 1 + vs(*(u32*)(m + 0x68));
    }
    total += 1 * *(int*)(m + 0x58);
    for (i = 0; i < *(int*)(m + 0x58); i++)
        total += ms_14078de80(get(m + 0x50, i));
    char* u = P(m, 8);
    if (u && *(u64*)(u + 8))
        total += sub_140b01e10(m + 8);
    *(int*)(m + 0x14) = total;
    return total;
}
