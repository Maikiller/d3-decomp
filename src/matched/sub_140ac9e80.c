extern "C" void sub_140175be0(void *);
extern "C" char g_141161bc0;
extern "C" void sub_140acba00(void *);
struct sub_140ad1da0 { void *table; ~sub_140ad1da0(); };
struct Buffer {
    char *ptr;
    __int64 length, capacity;
    char local[0x78 - 0x20];
    __forceinline ~Buffer() { if (capacity >= 0) sub_140175be0(ptr); }
};
struct sub_14056ae80 { char d[8]; ~sub_14056ae80(); };
struct Owner : sub_140ad1da0 { Buffer buffer; sub_14056ae80 member; ~Owner(); };
Owner::~Owner() {
    table = &g_141161bc0;
    sub_140acba00(this);
}
void sub_140ac9e80(Owner *p) { p->~Owner(); }
