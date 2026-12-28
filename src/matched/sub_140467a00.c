struct Tag {};
struct Elem { char d[0x30]; };
extern "C" void sub_140467150(Elem *, Elem *, Tag);
extern "C" void sub_140175be0(void *);
extern "C" void sub_140175be0(void *);
struct Vec {
    Elem *ptr;
    __int64 count;
    __int64 capacity;
    ~Vec() { Tag t; sub_140467150(ptr, ptr + count, t); if (capacity >= 0) { sub_140175be0(ptr); ptr = 0; } }
};
extern "C" void sub_140467a00(Vec *v) {
    v->~Vec();
}
