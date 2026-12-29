extern "C" {
extern char *g_1416f6538;
void sub_1401204a0(void *);
void sub_1401204b0(void *);
void *sub_140172fc0(void *);
void sub_140175490(void *, unsigned __int64);
}
struct Lock {
    void *mutex;
    Lock(void *p) : mutex(p) { sub_1401204a0(mutex); }
    ~Lock() { sub_1401204b0(mutex); }
};
extern "C" void *sub_1401b7cd0()
{
    Lock guard(g_1416f6538 + 0xc0);
    void *p = sub_140172fc0(g_1416f6538 + 0x60);
    sub_140175490(p, 0x70);
    return p;
}
