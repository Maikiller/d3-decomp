typedef unsigned __int64 u64;
typedef unsigned int u32;
typedef unsigned char u8;
#define P(b, o) (*(char**)((char*)(b) + (o)))
#define H (*(u32*)((char*)m + 0x10))
u8* sub_140af8830(u32 v, u8* t);
u8* sub_140f38310(void* s, u8* t);
extern char* g_def;
u8* sub_1407520c0(int n, u8 v, u8* t);
u8* sub_14072d4e0(int n, void* v, u8* t);
u8* sub_140b046f0(void* u, u8* t);
inline bool hb(char* m, int i) { return (*(u32*)(m + 0x10) & (1u << (i % 32))) != 0; }
inline u8* wv(u32 v, u8* t) { if (v < 0x80) { *t = (u8)v; return t + 1; } return sub_140af8830(v, t); }
u8* sub_140f383f0(char* m, u8* t)
{
    if (hb(m, 0)) {
        char* s = P(m, 0x18) ? P(m, 0x18) : P(g_def, 0x18);
        *t++ = 0xa;
        t = wv(*(u32*)(s + 0x14), t);
        t = sub_140f38310(s, t);
    }
    if (hb(m, 1)) {
        t = sub_1407520c0(0x2, *(u8*)((char*)m + 0x20), t);
    }
    if (hb(m, 2)) {
        t = sub_1407520c0(0x3, *(u8*)((char*)m + 0x21), t);
    }
    if (hb(m, 3)) {
        t = sub_1407520c0(0x4, *(u8*)((char*)m + 0x22), t);
    }
    if (hb(m, 4)) {
        t = sub_1407520c0(0x5, *(u8*)((char*)m + 0x23), t);
    }
    if (hb(m, 5)) {
        u32 v = *(int*)((char*)m + 0x24);
        *t++ = 0x30;
        t = wv(v, t);
    }
    if (hb(m, 6)) {
        t = sub_14072d4e0(0x7, P(m, 0x28), t);
    }
    char* u = P(m, 8);
    if (u && *(u64*)(u + 8))
        return sub_140b046f0(m + 8, t);
    return t;
}
