typedef void (*Fn)(void*);
extern Fn g_141414840;
void sub_140c49e40(Fn *f, void **p) {
    if (p[3]) {
        f[3](p[3]);
        p[3] = 0;
    }
    p[4] = 0;
    g_141414840(p);
}
