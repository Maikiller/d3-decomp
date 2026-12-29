typedef unsigned __int64 u64;
extern "C" void sub_1401204a0(void *);
extern "C" void sub_1401204b0(void *);
extern "C" bool sub_14011ec00(void *, u64, int);
extern "C" unsigned long (*g_140fc1660)(void);
extern "C" void sub_14011ebe0(unsigned long);
extern "C" void sub_14011eb70(int);
extern "C" bool sub_14011b710(void *, void *, int, int *);
extern "C" void *g_141464608;
struct Lock {
    void *cs;
    Lock(void *p) : cs(p) { sub_1401204a0(cs); }
    ~Lock() { sub_1401204b0(cs); }
};
extern "C" bool sub_140119850(void *a, void *b, char *c, int *out)
{
    Lock lock(g_141464608);
    if (!sub_14011ec00(a, ((u64)*(unsigned *)(c + 0x14) << 32) | *(unsigned *)(c + 0x10), 0)) {
        *out = 0;
        sub_14011ebe0(g_140fc1660());
        sub_14011eb70(9);
        return false;
    }
    return sub_14011b710(a, b, 0, out);
}
