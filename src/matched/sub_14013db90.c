#include <memory>
struct T { char p[0x38]; };
void sub_14013db90(std::allocator<T>* a, T* p, size_t n) { a->deallocate(p, n); }
