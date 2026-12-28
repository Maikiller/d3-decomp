#include <memory>
struct T { char p[0x70]; };
void sub_140160a00(std::allocator<T>* a, T* p, size_t n) { a->deallocate(p, n); }
