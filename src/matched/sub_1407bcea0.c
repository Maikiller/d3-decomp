typedef unsigned __int64 u64;
typedef unsigned int u32;
typedef unsigned char u8;
#define P(b, o) (*(char**)((char*)(b) + (o)))
u8* sub_140af8830(u32 v, u8* t);
void sub_140af9260(int n, int v, void* t);
void sub_140af9030(int n, u8 v, void* t);
void sub_140af9520(int n, void* v, void* t);
void* sub_1401bf7c0(void* r, int i);
inline void* get(void* r, int i) { return sub_1401bf7c0(r, i); }
void sub_140af9460(int n, void* v, void* t);
extern char* g_def;
void sub_140af9710(int n, int v, void* t);
void sub_140b04570(void* u, void* t);
inline bool hb(char* m, int i) { return (*(u32*)(m + 0x10) & (1u << (i % 32))) != 0; }
inline u8* wv(u32 v, u8* t) { if (v < 0x80) { *t = (u8)v; return t + 1; } return sub_140af8830(v, t); }
inline u8* wf(u32 v, u8* t) { t[0] = (u8)v; t[1] = (u8)(v >> 8); t[2] = (u8)(v >> 16); t[3] = (u8)(v >> 24); return t + 4; }
inline u8* wt(int f, int w, u8* t) { return wv((u32)((f << 3) | w), t); }
inline u8* wfx(int f, u32 v, u8* t) { t = wt(f, 5, t); return wf(v, t); }
inline u8* wu(int f, u32 v, u8* t) { t = wt(f, 0, t); return wv(v, t); }
inline u8* wsi(int f, int v, u8* t) { t = wt(f, 0, t); return wv((u32)((v << 1) ^ (v >> 31)), t); }
void sub_1407bcea0(char* m, void* t)
{
    int i;
    if (hb(m, 0)) {
        sub_140af9260(0x1, *(int*)((char*)m + 0x18), t);
    }
    if (hb(m, 1)) {
        sub_140af9030(0x2, *(u8*)((char*)m + 0x2c), t);
    }
    if (hb(m, 2)) {
        sub_140af9260(0x3, *(int*)((char*)m + 0x1c), t);
    }
    if (hb(m, 3)) {
        sub_140af9520(0x4, P(m, 0x20), t);
    }
    if (hb(m, 4)) {
        sub_140af9260(0x5, *(int*)((char*)m + 0x28), t);
    }
    for (i = 0; i < *(int*)((char*)m + 0x38); i++) {
        sub_140af9460(0x6, get(m + 0x30, i), t);
    }
    if (hb(m, 6)) {
        sub_140af9030(0x7, *(u8*)((char*)m + 0x2d), t);
    }
    if (hb(m, 7)) {
        sub_140af9030(0x8, *(u8*)((char*)m + 0x2e), t);
    }
    if (hb(m, 8)) {
        sub_140af9460(0x9, P(m, 0x48) ? P(m, 0x48) : P(g_def, 0x48), t);
    }
    for (i = 0; i < *(int*)((char*)m + 0x58); i++) {
        sub_140af9460(0xa, get(m + 0x50, i), t);
    }
    if (hb(m, 11)) {
        sub_140af9260(0xb, *(int*)((char*)m + 0x6c), t);
    }
    if (hb(m, 12)) {
        sub_140af9260(0xc, *(int*)((char*)m + 0x70), t);
    }
    if (hb(m, 13)) {
        sub_140af9260(0xd, *(int*)((char*)m + 0x74), t);
    }
    if (hb(m, 14)) {
        sub_140af9710(0xe, *(int*)((char*)m + 0x78), t);
    }
    if (hb(m, 10)) {
        sub_140af9710(0xf, *(int*)((char*)m + 0x68), t);
    }
    char* u = P(m, 8);
    if (u && *(u64*)(u + 8))
        sub_140b04570(m + 8, t);
}
