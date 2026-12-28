struct Tag {};
struct Elem { char d[0x28]; };
extern "C" void sub_14044cf40(Elem *, Elem *, Tag);
extern "C" void sub_140175be0(void *);
struct Buffer {
    Elem *ptr;
    __int64 count;
    __int64 capacity;
    __forceinline void destroy(Elem *first, Elem *last) { Tag t; sub_14044cf40(first, last, t); }
    ~Buffer() { destroy(ptr, ptr + count); if (capacity >= 0) { sub_140175be0(ptr); ptr = 0; } }
};
struct sub_1406acb90 { void *header; Buffer b; ~sub_1406acb90(); };
sub_1406acb90::~sub_1406acb90() {}
