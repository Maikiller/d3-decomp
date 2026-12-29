extern "C" void sub_1407d6a30(void *, int, unsigned char, int);
extern "C" char g_1410ba828;
struct Base {
    Base(int a, unsigned char b, bool c);
    ~Base();
};
struct Obj : Base {
    Obj(unsigned char v);
};
Obj::Obj(unsigned char v) : Base(0, v, false) {
    *(void **)this = &g_1410ba828;
}
