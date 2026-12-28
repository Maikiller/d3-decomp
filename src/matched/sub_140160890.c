#include <memory>
struct T { char p[0x3a]; };
void sub_140160890(std::allocator<T>* a, T* p, size_t n) { a->deallocate(p, n); }
