extern "C" void sub_14051f540(void *, const void *);
struct M { char d[0xb0]; M(const M &o) { sub_14051f540(this, &o); } ~M(); };
struct T { M m; };
inline void *operator new(unsigned __int64, void *p) { return p; }
void operator delete(void *, void *);
extern "C" T *sub_14064ec80(T *first, T *last, T *dest) {
    for (; first != last; ++first, ++dest)
        new (dest) T(*first);
    return dest;
}
