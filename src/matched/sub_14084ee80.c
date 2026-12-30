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
    char pad[0x20];
    Str *a;
    char pad1[0x18];
    Str *b, *c;
    char pad2[8];
    Item *e;
    Str *d, *f;
    Item *g;
    void SharedDtor();
};
extern "C" Msg *g_1417a88f8;
void Msg::SharedDtor() {
    if (a != g_14180aec8) delete a;
    if (b != g_14180aec8) delete b;
    if (c != g_14180aec8) delete c;
    if (d != g_14180aec8) delete d;
    if (f != g_14180aec8) delete f;
    if (this != g_1417a88f8) {
        delete e;
        delete g;
    }
}
extern "C" void sub_14084ee80(Msg *p) { p->SharedDtor(); }
