extern "C" void sub_1401ff980(void *);
struct M { char d[0x2d0]; ~M() { sub_1401ff980(this); } };
struct T { M m; };
extern "C" void sub_140209bb0(T *first, T *last) { for (; first != last; ++first) first->~T(); }
