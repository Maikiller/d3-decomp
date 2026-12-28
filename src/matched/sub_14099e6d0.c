typedef unsigned __int64 u64;
typedef unsigned int u32;
int sub_140af83c0(u32 v);
int sub_140af8400(const void* s);
int sub_140b01e10(void* u);
void* sub_1401bf7c0(void* r, int i);
int sub_140930a60(void* s);
#define P(b, o) (*(char**)((char*)(b) + (o)))
inline bool hb(char* m, int i) { return (*(u32*)(m + 0x10) & (1u << (i % 32))) != 0; }
inline int vs(u32 v) { if (v < 0x80) return 1; return sub_140af83c0(v); }
inline int is(int v) { if (v < 0) return 10; return vs((u32)v); }
inline int ss(char* s) { return vs(*(u32*)(s + 8)) + *(int*)(s + 8); }
inline void* get(void* r, int i) { return sub_1401bf7c0(r, i); }
inline int ms_140930a60(void* p) { int n = sub_140930a60(p); return vs(n) + n; }
int sub_14099e6d0(char* m)
{
    int total = 0;
    int i;
    if (*(u32*)(m + 0x10) & 0xff) {
        if (hb(m, 0)) total += 9;
        if (hb(m, 1)) total += 1 + ss(P(m, 0x20));
        if (hb(m, 2)) total += 1 + vs(*(u32*)(m + 0x40));
        if (hb(m, 4)) total += 1 + sub_140af8400(P(m, 0x48));
        if (hb(m, 5)) total += 5;
    }
    total += 1 * *(int*)(m + 0x30);
    for (i = 0; i < *(int*)(m + 0x30); i++)
        total += ms_140930a60(get(m + 0x28, i));
    char* u = P(m, 8);
    if (u && *(u64*)(u + 8))
        total += sub_140b01e10(m + 8);
    *(int*)(m + 0x14) = total;
    return total;
}
