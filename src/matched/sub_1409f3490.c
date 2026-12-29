extern "C" bool sub_1404bac30(void *);
struct Pair {
    void *a;
    void *b;
    Pair(const char *s) : a(*(void **)(s + 0xd8)), b(*(void **)(s + 0xe0)) { if (b && !sub_1404bac30(b)) a = 0; }
    ~Pair();
};
struct Source { Pair sub_1409f3490(); };
Pair Source::sub_1409f3490() {
    return Pair((const char *)this);
}
