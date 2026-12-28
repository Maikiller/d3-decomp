extern "C" void *sub_140920bb0(void);
typedef void (*F)(void *, unsigned, int, int, void *, void *);
extern "C" void sub_1409bc6e0(int a, void *b, void *c) {
    void *p = sub_140920bb0();
    F *vt = *(F **)p;
    F f = *(F volatile *)(vt + 5);
    f(p, 0x65446991, 0x3, a, b, c);
}
