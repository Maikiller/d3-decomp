extern "C" void *g_14180aed8;
extern "C" char g_141089280[], g_141089298[];
extern "C" void sub_140ad1500(void);
struct Closure {
    void *vt; void (*fn)(void); bool del;
    Closure(void (*f)(void)) { vt = g_141089280; vt = g_141089298; fn = f; del = false; }
    ~Closure() { sub_140ad11c0(); }
    void sub_140ad11c0();
};
extern "C" void sub_140ae0e50(void *, Closure *);
extern "C" void sub_140ad1540(void) {
    if (*(void *volatile *)&g_14180aed8 != (void *)2) {
        Closure c(sub_140ad1500);
        sub_140ae0e50(&g_14180aed8, &c);
    }
}
