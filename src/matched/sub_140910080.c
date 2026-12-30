extern "C" void sub_140175be0(void *);
struct sub_14090fc00 { ~sub_14090fc00(); };
struct Tail : sub_14090fc00 { ~Tail() {} };
struct Arr {
    void *vtable, *data;
    __int64 size, capacity;
    char extra[0x10];
    ~Arr() { if (capacity >= 0) sub_140175be0(data); }
};
struct Member { Arr arr; Tail tail; };
struct sub_140910080 { void *vtable; Member member; ~sub_140910080(); };
sub_140910080::~sub_140910080() {}
