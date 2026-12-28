typedef unsigned __int64 u64;
typedef unsigned int u32;
typedef unsigned char u8;
#define P(b, o) (*(char**)((char*)(b) + (o)))
u8* sub_140af8830(u32 v, u8* t);
void sub_140af9710(int n, int v, void* t);
void* sub_1401bf7c0(void* r, int i);
inline void* get(void* r, int i) { return sub_1401bf7c0(r, i); }
void sub_140af9460(int n, void* v, void* t);
void sub_140af93d0(int n, void* v, void* t);
void sub_140b04570(void* u, void* t);
inline bool hb(char* m, int i) { return (*(u32*)(m + 0x10) & (1u << (i % 32))) != 0; }
inline u8* wv(u32 v, u8* t) { if (v < 0x80) { *t = (u8)v; return t + 1; } return sub_140af8830(v, t); }
inline u8* wf(u32 v, u8* t) { t[0] = (u8)v; t[1] = (u8)(v >> 8); t[2] = (u8)(v >> 16); t[3] = (u8)(v >> 24); return t + 4; }
inline u8* wt(int f, int w, u8* t) { return wv((u32)((f << 3) | w), t); }
inline u8* wfx(int f, u32 v, u8* t) { t = wt(f, 5, t); return wf(v, t); }
inline u8* wu(int f, u32 v, u8* t) { t = wt(f, 0, t); return wv(v, t); }
inline u8* wsi(int f, int v, u8* t) { t = wt(f, 0, t); return wv((u32)((v << 1) ^ (v >> 31)), t); }
void sub_1407bc810(char* m, void* t)
{
    int i;
    if (hb(m, 0)) {
        sub_140af9710(0x1, *(int*)((char*)m + 0x18), t);
    }
    if (hb(m, 1)) {
        sub_140af9710(0x2, *(int*)((char*)m + 0x1c), t);
    }
    for (i = 0; i < *(int*)((char*)m + 0x28); i++) {
        sub_140af9460(0x3, get(m + 0x20, i), t);
    }
    if (hb(m, 3)) {
        sub_140af9710(0x4, *(int*)((char*)m + 0x38), t);
    }
    if (hb(m, 4)) {
        sub_140af9710(0x5, *(int*)((char*)m + 0x3c), t);
    }
    if (hb(m, 5)) {
        sub_140af93d0(0x6, P(m, 0x40), t);
    }
    char* u = P(m, 8);
    if (u && *(u64*)(u + 8))
        sub_140b04570(m + 8, t);
}
