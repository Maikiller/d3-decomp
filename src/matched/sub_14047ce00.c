extern "C" char *sub_14036fb10();
extern "C" int sub_140120230(void *);
extern "C" void sub_140175470(void *);
struct R { void *a; void (*destroy)(void *); void *b; int cnt; };
struct Ptr { R *p; ~Ptr() { if (p) { if (!sub_140120230((char *)p + 0x10)) { R *q = p; q->destroy((char *)q + 0x18); sub_140175470(q); } p = 0; } } };
struct Tag {};
extern "C" Ptr sub_140478110(const Tag &);
struct I { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void add(const Ptr &); };
extern "C" void *g_1416c5cd0;
extern "C" void sub_14047ce00() {
    if (g_1416c5cd0) {
        I *i = *(I **)(*(char **)(sub_14036fb10() + 0x20) + 0x48);
        typedef void (*Add)(I *, const Ptr &);
        Add fn = (*(Add **)i)[17];
        Ptr p = sub_140478110(Tag());
        fn(i, p);
    }
}
