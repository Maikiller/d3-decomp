extern "C" void sub_1402a2650(void *, const void *);
struct M { char d[0x2d0]; M(const M &o) { sub_1402a2650(this, &o); } ~M(); };
struct T { M m; };
inline void *operator new(unsigned __int64, void *p) { return p; }
void operator delete(void *, void *);
extern "C" T *sub_1402f5320(T *first, T *last, T *dest) {
    for (; first != last; ++first, ++dest)
        new (dest) T(*first);
    return dest;
}
