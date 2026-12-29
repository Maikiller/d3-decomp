typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
#define U(p,o) (*(unsigned*)((char*)(p)+(o)))
struct sub_1408aa7c0 {
    char b[0x20];
    sub_1408aa7c0();
    void *operator new(u64) { return sub_140175460(0x20); }
    void operator delete(void *);
};
inline sub_1408aa7c0 *sub_a(char *m) {
    U(m,0x10) |= 0x1;
    sub_1408aa7c0 *p = *(sub_1408aa7c0 **)(m+0x18);
    if (!p) { p = new sub_1408aa7c0; *(sub_1408aa7c0 **)(m+0x18) = p; }
    return p;
}
inline sub_1408aa7c0 *sub_b(char *m) {
    U(m,0x10) |= 0x2;
    sub_1408aa7c0 *p = *(sub_1408aa7c0 **)(m+0x18);
    if (!p) { p = new sub_1408aa7c0; *(sub_1408aa7c0 **)(m+0x18) = p; }
    return p;
}
inline void set4(char *d, unsigned v) { U(d,0x10) |= 0x4; U(d,0x24) = v; }
inline void set2(char *d, unsigned v) { U(d,0x10) |= 0x2; U(d,0x20) = v; }
inline void seta(sub_1408aa7c0 *a, unsigned v) { U(a,0x10) |= 0x1; U(a,0x18) = v; }
inline void setb(sub_1408aa7c0 *a, unsigned v) { U(a,0x10) |= 0x2; U(a,0x1c) = v; }
void sub_1406e84f0(int *src, char *dst) {
    set4(dst, src[0]);
    set2(dst, src[1]);
    seta(sub_a(dst), src[2]);
    setb(sub_b(dst), src[3]);
}
