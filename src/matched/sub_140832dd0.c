extern char *g_1417a47b0;
void sub_1401204a0(void *);
void sub_1401204b0(void *);
struct Lock {
    void *mutex;
    Lock(void *p) : mutex(p) { sub_1401204a0(p); }
    ~Lock() { sub_1401204b0(mutex); }
};
void sub_140832dd0() {
    Lock lock(g_1417a47b0 + 8);
    g_1417a47b0[0x376] = 1;
}
