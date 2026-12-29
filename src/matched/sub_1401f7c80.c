extern "C" void sub_14017db80(void *);
struct M { char d[0x20]; ~M() { sub_14017db80(this); } };
struct T { M m; };
extern "C" void sub_1401f7c80(T *first, T *last) { for (; first != last; ++first) first->~T(); }
