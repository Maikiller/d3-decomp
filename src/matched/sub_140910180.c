extern "C" void sub_1404badf0(void *), sub_140175be0(void *);
struct String {
    void *data;
    long long size, capacity;
    ~String() { if (capacity >= 0) sub_140175be0(data); }
};
struct Object : String {
    ~Object() { if (*(void **)((char *)this + 0x30)) sub_1404badf0(*(void **)((char *)this + 0x30)); }
};
extern "C" void sub_140910180(Object *p) { p->~Object(); }
