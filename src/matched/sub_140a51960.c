extern "C" void sub_140175be0(void *);
extern "C" char g_1411588f8;
extern "C" void sub_140a58dd0(void *);
struct sub_140ad1da0 { void *table; ~sub_140ad1da0(); };
struct Buffer {
    char *ptr;
    __int64 length, capacity;
    char local[0x78 - 0x20];
    __forceinline ~Buffer() { if (capacity >= 0) sub_140175be0(ptr); }
};
struct sub_14071ec70 { char d[8]; ~sub_14071ec70(); };
struct Owner : sub_140ad1da0 { Buffer buffer; sub_14071ec70 member; ~Owner(); };
Owner::~Owner() {
    table = &g_1411588f8;
    sub_140a58dd0(this);
}
void sub_140a51960(Owner *p) { p->~Owner(); }
