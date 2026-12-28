extern "C" void sub_1404badf0(void *);
#pragma code_seg(".aux")
struct Owned {
    void *ptr;
    __forceinline ~Owned() { if (ptr) sub_1404badf0(ptr); }
};
struct Owner {
    char header[0x10];
    Owned first;
    char gap[0x8];
    Owned second;
    __forceinline ~Owner() {}
};
#pragma code_seg()
extern "C" void sub_1409f26b0(Owner *p) { p->~Owner(); }
