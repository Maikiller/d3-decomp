#include <memory>
struct T { char d[96]; };
extern "C" void sub_140e384c0(std::allocator<T> *a, T *p, unsigned __int64 n) { a->deallocate(p, n); }
