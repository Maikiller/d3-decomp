extern "C" void sub_140851c10(void *);
struct M { char d[0x48]; ~M() { sub_140851c10(this); } };
struct T { M m; };
extern "C" void sub_140439370(T *first, T *last) { for (; first != last; ++first) first->~T(); }
