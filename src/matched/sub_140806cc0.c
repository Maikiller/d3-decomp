typedef unsigned __int64 u64;
typedef unsigned int u32;
typedef unsigned char u8;
#define P(b, o) (*(char**)((char*)(b) + (o)))
#define H (*(u32*)((char*)m + 0x10))
u8* sub_140af8830(u32 v, u8* t);
u8* sub_1407bf2c0(void* s, u8* t);
extern char* g_def;
u8* sub_14072d460(int n, void* v, u8* t);
u8* sub_14072d4e0(int n, void* v, u8* t);
u8* sub_140b046f0(void* u, u8* t);
inline bool hb(char* m, int i) { return (*(u32*)(m + 0x10) & (1u << (i % 32))) != 0; }
inline u8* wv(u32 v, u8* t) { if (v < 0x80) { *t = (u8)v; return t + 1; } return sub_140af8830(v, t); }
inline u8* wf(u32 v, u8* t) { t[0] = (u8)v; t[1] = (u8)(v >> 8); t[2] = (u8)(v >> 16); t[3] = (u8)(v >> 24); return t + 4; }
inline u8* wt(int f, int w, u8* t) { return wv((u32)((f << 3) | w), t); }
inline u8* wfx(int f, u32 v, u8* t) { t = wt(f, 5, t); return wf(v, t); }
inline u8* wu(int f, u32 v, u8* t) { t = wt(f, 0, t); return wv(v, t); }
inline u8* wsi(int f, int v, u8* t) { t = wt(f, 0, t); return wv((u32)((v << 1) ^ (v >> 31)), t); }
u8* sub_140806cc0(char* m, u8* t)
{
    if (hb(m, 0)) {
        char* s = P(m, 0x18) ? P(m, 0x18) : P(g_def, 0x18);
        t[0] = 0xa;
        t = wv(*(u32*)(s + 0x14), t + 1);
        t = sub_1407bf2c0(s, t);
    }
    if (hb(m, 1)) {
        t = sub_14072d460(0x2, P(m, 0x20), t);
    }
    if (hb(m, 2)) {
        t = wsi(3, *(int*)((char*)m + 0x28), t);
    }
    if (hb(m, 3)) {
        t = wu(4, *(int*)((char*)m + 0x2c), t);
    }
    if (hb(m, 4)) {
        t = wfx(5, *(int*)((char*)m + 0x38), t);
    }
    if (hb(m, 5)) {
        t = sub_14072d4e0(0x6, P(m, 0x30), t);
    }
    char* u = P(m, 8);
    if (u && *(u64*)(u + 8))
        return sub_140b046f0(m + 8, t);
    return t;
}
