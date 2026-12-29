extern "C" void sub_14017da80(void *, const void *);
struct S { char d[0x18]; ~S(); S(const S &o) { sub_14017da80(this, &o); } };
struct T { void *k; S s; };
inline void *operator new(unsigned __int64, void *p) { return p; }
void operator delete(void *, void *);
extern "C" T *sub_1405092a0(T *first, T *last, T *dest) {
    for (; first != last; ++first, ++dest)
        new (dest) T(*first);
    return dest;
}
