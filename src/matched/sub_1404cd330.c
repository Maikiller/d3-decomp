typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
struct sub_1404cd010 {
    char d[0x80];
    sub_1404cd010();
    static void *operator new(u64 n) { return sub_140175460(n); }
};
extern "C" sub_1404cd010 *g_1416c60f0;
extern "C" void sub_1404cd330() {
    g_1416c60f0 = new sub_1404cd010;
}
