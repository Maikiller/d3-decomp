#include <memory>
struct T { char p[0x84]; };
void sub_1401608d0(std::allocator<T>* a, T* p, size_t n) { a->deallocate(p, n); }
