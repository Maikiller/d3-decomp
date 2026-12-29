extern "C" void (*g_140fc2810)(void *, int);
extern "C" void (*g_140fc27f8)(void *);
extern "C" int (*g_140fc27e0)(void *);
extern "C" int (*g_140fc27d8)(void *, int);
extern "C" void (*g_140fc2818)(void *);
struct G { char d[0x40]; G(int v) { g_140fc2810(this, v); } ~G() { g_140fc2818(this); } };
extern "C" void sub_1401749a0(int *p) {
    G g(*p);
    g_140fc27f8(&g);
    if (g_140fc27e0(&g) == 1) *p = g_140fc27d8(&g, 0);
}
