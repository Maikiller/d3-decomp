struct Root;
extern "C" Root *g_141470d80;
extern "C" int sub_1401a8890(int);
extern "C" void sub_1401204a0(void *);
extern "C" void sub_1401204b0(void *);
struct Entry { void sub_1401a9360(); };
struct Mgr { Entry *sub_1401a7800(unsigned short); };
struct Root { char pad[0x44d0]; Mgr *mgr; };
struct Lock {
    void *cs;
    Lock(void *c) : cs(c) { sub_1401204a0(c); }
    ~Lock() { sub_1401204b0(cs); }
};
extern "C" void sub_1401a85b0(int id) {
    char *m = (char *)g_141470d80;
    if (m && *(void **)(m + 0x44d0) && sub_1401a8890(id)) {
        Lock lock(m + 0x45b0);
        g_141470d80->mgr->sub_1401a7800((unsigned short)id)->sub_1401a9360();
    }
}
