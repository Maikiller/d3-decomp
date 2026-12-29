extern "C" void *sub_140175460(unsigned __int64);
struct sub_14096ed30 {
    char d[0x28];
    sub_14096ed30();
    __forceinline void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
sub_14096ed30 *sub_1409704c0(void *unused) { return new sub_14096ed30; }
