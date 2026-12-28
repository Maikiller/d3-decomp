typedef unsigned __int64 u64;
typedef unsigned int u32;
typedef unsigned char u8;
#define P(b, o) (*(char**)((char*)(b) + (o)))
u8* sub_140af8830(u32 v, u8* t);
u8* sub_14072d3e0(int n, int v, u8* t);
u8* sub_1407520c0(int n, u8 v, u8* t);
u8* sub_140af8980(u64 v, u8* t);
void* sub_1401bf7c0(void* r, int i);
u8* sub_1408b1360(void* s, u8* t);
extern char* g_def;
u8* sub_1407838c0(int n, void* v, u8* t);
u8* sub_1407c1140(void* s, u8* t);
u8* sub_140b046f0(void* u, u8* t);
inline bool hb(char* m, int i) { return (*(u32*)(m + 0x10) & (1u << (i % 32))) != 0; }
inline u8* wv(u32 v, u8* t) { if (v < 0x80) { *t = (u8)v; return t + 1; } return sub_140af8830(v, t); }
inline u8* wf(u32 v, u8* t) { t[0] = (u8)v; t[1] = (u8)(v >> 8); t[2] = (u8)(v >> 16); t[3] = (u8)(v >> 24); return t + 4; }
inline u8* wt(int f, int w, u8* t) { return wv((u32)((f << 3) | w), t); }
inline u8* wfx(int f, u32 v, u8* t) { t = wt(f, 5, t); return wf(v, t); }
inline u8* wu(int f, u32 v, u8* t) { t = wt(f, 0, t); return wv(v, t); }
inline u8* wsi(int f, int v, u8* t) { t = wt(f, 0, t); return wv((u32)((v << 1) ^ (v >> 31)), t); }
u8* sub_1407c1280(char* m, u8* t)
{
    int i;
    if (hb(m, 0)) {
        t = sub_14072d3e0(0x1, *(int*)((char*)m + 0x18), t);
    }
    if (hb(m, 1)) {
        t = sub_1407520c0(0x2, *(u8*)((char*)m + 0x2c), t);
    }
    if (hb(m, 2)) {
        t = sub_14072d3e0(0x3, *(int*)((char*)m + 0x1c), t);
    }
    if (hb(m, 3)) {
        __int64 v = *(__int64*)((char*)m + 0x20);
        t[0] = 0x20;
        t = sub_140af8980((u64)((v << 1) ^ (v >> 63)), t + 1);
    }
    if (hb(m, 4)) {
        t = sub_14072d3e0(0x5, *(int*)((char*)m + 0x28), t);
    }
    for (i = 0; i < *(int*)((char*)m + 0x38); i++) {
        char* s = (char*)sub_1401bf7c0(m + 0x30, i);
        t[0] = 0x32;
        t = wv(*(u32*)(s + 0x14), t + 1);
        t = sub_1408b1360(s, t);
    }
    if (hb(m, 6)) {
        u8 v = *(u8*)((char*)m + 0x2d);
        t[0] = 0x38;
        t[1] = v ? 1 : 0;
        t += 2;
    }
    if (hb(m, 7)) {
        u8 v = *(u8*)((char*)m + 0x2e);
        t[0] = 0x40;
        t[1] = v ? 1 : 0;
        t += 2;
    }
    if (hb(m, 8)) {
        t = sub_1407838c0(0x9, P(m, 0x48) ? P(m, 0x48) : P(g_def, 0x48), t);
    }
    for (i = 0; i < *(int*)((char*)m + 0x58); i++) {
        char* s = (char*)sub_1401bf7c0(m + 0x50, i);
        t[0] = 0x52;
        t = wv(*(u32*)(s + 0x14), t + 1);
        t = sub_1407c1140(s, t);
    }
    if (hb(m, 11)) {
        t = sub_14072d3e0(0xb, *(int*)((char*)m + 0x6c), t);
    }
    if (hb(m, 12)) {
        t = sub_14072d3e0(0xc, *(int*)((char*)m + 0x70), t);
    }
    if (hb(m, 13)) {
        t = sub_14072d3e0(0xd, *(int*)((char*)m + 0x74), t);
    }
    if (hb(m, 14)) {
        t = wu(14, *(int*)((char*)m + 0x78), t);
    }
    if (hb(m, 10)) {
        t = wu(15, *(int*)((char*)m + 0x68), t);
    }
    char* u = P(m, 8);
    if (u && *(u64*)(u + 8))
        return sub_140b046f0(m + 8, t);
    return t;
}
