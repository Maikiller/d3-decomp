extern "C" void sub_1408c6400(void *, const void *);
inline void *operator new(unsigned __int64, void *p) { return p; }
inline void operator delete(void *, void *) {}
struct B { void *a; void *b; B() : b(0) {} ~B(); };
struct T : B { void *c; void *d; T(const T &o) { sub_1408c6400(this, &o); } };
extern "C" T *sub_1408c2b80(T *first, T *last, T *dest) {
    for (; first != last; ++first, ++dest) new (dest) T(*first);
    return dest;
}
