extern "C" void *sub_140175460(unsigned __int64);
struct sub_14091acf0 {
    char data[0x40];
    void *operator new(size_t n) { return sub_140175460(n); }
    void operator delete(void *);
    sub_14091acf0(void *);
};
extern "C" sub_14091acf0 *sub_14091a840(void *ctx, void *p)
{
    return new sub_14091acf0(p);
}
