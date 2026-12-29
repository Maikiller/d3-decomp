extern "C" void sub_14017da10(char *);
struct Handle {
    char *ptr;
    ~Handle() { ptr = 0; }
};
extern "C" void sub_14087d340(int i, Handle owner) {
    sub_14017da10(owner.ptr + 0x8 + (__int64)i * 0x54);
}
