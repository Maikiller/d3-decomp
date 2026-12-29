extern "C" void sub_1408c6660(void *);
struct M { char d[0x20]; ~M() { sub_1408c6660(this); } };
struct T { M m; };
extern "C" void sub_1408c28c0(T *first, T *last) { for (; first != last; ++first) first->~T(); }
