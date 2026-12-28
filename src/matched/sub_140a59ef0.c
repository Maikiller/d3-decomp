extern "C" void *sub_140175460(unsigned __int64);
extern "C" void sub_140175470(void *, unsigned __int64);
extern "C" void sub_140a59f80(void *, void *);
extern "C" char g_141159380;

struct Block {
    void *table;
    int strong, weak;
    char data[0x1f8];
    void *operator new(size_t size) noexcept { return sub_140175460(size); }
    void operator delete(void *p, size_t size) { sub_140175470(p, size); }
    Block(void *arg) : strong(1), weak(1) {
        table = &g_141159380;
        sub_140a59f80(data, arg);
    }
};
struct Pair {
    void *value;
    Block *owner;
    ~Pair();
};

Pair sub_140a59ef0(void *arg)
{
    Block *block = new Block(arg);
    return {block->data, block};
}
