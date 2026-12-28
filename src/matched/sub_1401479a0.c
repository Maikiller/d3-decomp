extern "C" char g_140fcbef8, g_140fca438;
extern "C" void sub_140147700(void *);
struct Base {
    ~Base() {
        *(void **)this = &g_140fca438;
        sub_140147700((char *)this + 0x10);
    }
};
struct Derived : Base {
    ~Derived() { *(void **)this = &g_140fcbef8; }
};
extern "C" void sub_1401479a0(Derived *p) { p->~Derived(); }
