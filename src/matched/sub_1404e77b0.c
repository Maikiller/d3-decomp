extern "C" void *sub_140175460(unsigned __int64);
extern "C" void sub_140175470(void *);
struct Block {
    char d[0x3000];
    __forceinline Block() {}
    __forceinline void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    __forceinline void operator delete(void *p) { sub_140175470(p); }
};
struct sub_1404e77b0 {
    int n; Block *b;
    sub_1404e77b0();
};
sub_1404e77b0::sub_1404e77b0() : n(0) { b = new Block; }
