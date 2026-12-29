extern "C" int sub_140120230(void *);
extern "C" void sub_140175470(void *, unsigned __int64);
void operator delete(void *, unsigned __int64);
struct Ref { void *unused; void (*destroy)(void *); int count; };
struct Item {
    Ref *ref;
    ~Item() {
        if (ref) {
            if (!sub_140120230((char *)ref + 0x10)) {
                Ref *r = ref;
                r->destroy((char *)r + 0x18);
                ((void (*)(void *))sub_140175470)(r);
            }
            ref = 0;
        }
    }
};
struct Holder {
    Item item;
    char pad[0x18];
    ~Holder() {}
};
extern "C" Holder *g_1416c5f18;
extern "C" void sub_14048c700()
{
    Holder *h = g_1416c5f18;
    if (h) {
        h->~Holder();
        sub_140175470(h, 0x8);
    }
    g_1416c5f18 = 0;
}
