extern char *g_1417a47b0;
void sub_1401204a0(void *);
void sub_1401204b0(void *);
struct Lock {
    void *p;
    Lock(void *q) : p(q) { sub_1401204a0(q); }
    ~Lock() { sub_1401204b0(p); }
};
extern "C" void sub_1408330c0()
{
    Lock lock(g_1417a47b0 + 0x8);
    *(int *)(g_1417a47b0 + 0x370) = 0x200;
}
