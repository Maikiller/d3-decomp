extern "C" void sub_1401204a0(void *);
extern "C" void sub_1401204b0(void *);
extern "C" void sub_140df4b00(void *, void *);
struct Lock {
    void *cs;
    Lock(void *c) : cs(c) { sub_1401204a0(c); }
    ~Lock() { sub_1401204b0(cs); }
};
extern "C" void sub_140df5c50(char *p, char *list) {
    Lock lock(p + 0x88);
    void **it = *(void ***)(list + 0x18);
    void **end = it + *(int *)(list + 0x20);
    for (; it != end; ++it)
        sub_140df4b00(p, *it);
}
