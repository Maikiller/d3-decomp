extern "C" void *sub_140175460(unsigned long long);
extern "C" char g_14115ec40[];
struct sub_140aa4ba0 {
    sub_140aa4ba0(void *, void *, void *);
};
struct Block {
    void *table;
    int strong, weak;
    sub_140aa4ba0 object;
    void *operator new(unsigned long long) { return sub_140175460(0x68); }
    void operator delete(void *);
    Block(void *a, void *b, void *c) : strong(1), weak(1), object((table = g_14115ec40, a), b, c) {}
};
struct Pair {
    void *value, *control;
    ~Pair();
    Pair(void *a, void *b, void *c) {
        Block *block = new Block(a,b,c);
        value = &block->object;
        control = block;
    }
};
Pair sub_140aa4aa0(void *a, void *b, void *c) {
    return Pair(a,b,c);
}
