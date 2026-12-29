typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
extern "C" void sub_140aa34b0(void *);
extern "C" char g_14115aaa8;
struct Obj {
    char d[0x60];
    Obj() { sub_140aa34b0(this); }
};
struct Count {
    void *table;
    int uses;
    int weaks;
    Count() : uses(1), weaks(1) {}
};
struct Mid : Count {
    Mid() { table = &g_14115aaa8; }
};
struct Block : Mid {
    Obj obj;
    static void *operator new(u64 n) { return sub_140175460(n); }
};
struct Shared {
    Obj *p;
    Block *rep;
    Shared(Block *b) : p(&b->obj), rep(b) {}
    ~Shared();
};
Shared sub_140a5f930() {
    return Shared(new Block);
}
