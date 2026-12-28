extern "C" void sub_140742020(void *);
struct sub_1401f8c60 { char d[8]; ~sub_1401f8c60(); };
struct Storage {
    char *ptr;
    int size;
    char data[0x44];
    __forceinline ~Storage() {
        size = 0;
        *(char *volatile *)&ptr = data;
        *(char *volatile *)&ptr = 0;
    }
};
struct Inner { Storage s; };
struct Member { Inner i; };
struct Impl { char header[0x10]; Member member; sub_1401f8c60 tail; __forceinline ~Impl() { sub_140742020(this); } };
struct Owner { Impl impl; ~Owner(); };
Owner::~Owner() {}
void sub_14073da00(Owner *p) { p->~Owner(); }
