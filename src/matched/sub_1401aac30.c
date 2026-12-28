int sub_140170f40(int, int, int);
void sub_140170df0(int, int, int, const char *, ...);
extern void *g_fn;
void f(char *s)
{
    void *fn = (*(void ***)(*(char **)(s + 0x4c8)))[0x150 / 8];
    if (fn != g_fn) {
        g_fn = fn;
        if (sub_140170f40(2, 3, 0)) sub_140170df0(2, 3, 0, "x", g_fn);
    }
    void *o = *(void **)(s + 0x4c8);
    (*(void (**)(void *))(*(char **)o + 0x150))(o);
}
