extern "C" void sub_140175be0(void *);
extern "C" void sub_140175470(void *, unsigned __int64);
struct Str {
    char *ptr; unsigned __int64 size; __int64 cap; char buf[16];
    ~Str() { if (cap >= 0) sub_140175be0(ptr); }
    void operator delete(void *p, unsigned __int64 n) { sub_140175470(p, n); }
};
extern "C" Str *g_14180aec8;
struct Item { virtual ~Item(); };
struct Msg {
    char pad[0x28];
    Str *a, *b, *c, *d;
    char pad2[8];
    Item *e;
    void SharedDtor();
};
extern "C" Msg *g_141808130;
void Msg::SharedDtor() {
    if (a != g_14180aec8) delete a;
    if (b != g_14180aec8) delete b;
    if (c != g_14180aec8) delete c;
    if (d != g_14180aec8) delete d;
    if (this != g_141808130) delete e;
}
extern "C" void sub_140932ac0(Msg *p) { p->SharedDtor(); }
