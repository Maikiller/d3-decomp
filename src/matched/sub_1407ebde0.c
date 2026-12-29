extern "C" void sub_1401ff7f0(void *);
struct M { char d[0x20]; ~M() { sub_1401ff7f0(this); } };
struct T { M m; };
extern "C" void sub_1407ebde0(T *first, T *last) { for (; first != last; ++first) first->~T(); }
