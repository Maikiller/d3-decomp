extern "C" bool sub_1404bac30(void *);
struct Pair {
    void *a;
    void *b;
    Pair(const char *s) : a(*(void **)(s + 0x28)), b(*(void **)(s + 0x30)) { if (b && !sub_1404bac30(b)) a = 0; }
    ~Pair();
};
struct Source { Pair sub_140a68f60(); };
Pair Source::sub_140a68f60() {
    return Pair((const char *)this);
}
