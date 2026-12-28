extern "C" void *sub_140175460(unsigned __int64);
struct sub_14012d400 {
    char data[0xe0];
    sub_14012d400();
    void *operator new(unsigned __int64 n) { return sub_140175460(n); }
    void operator delete(void *);
};
extern "C" sub_14012d400 *g_1414684b0;
extern "C" sub_14012d400 *sub_1401343f0() {
    if (!g_1414684b0) g_1414684b0 = new sub_14012d400;
    return g_1414684b0;
}
