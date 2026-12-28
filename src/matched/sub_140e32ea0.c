typedef unsigned __int64 u64;
void* operator new(u64);
struct T { char pad[0x88]; T(void*); };
T *f(void *x){ return new T(x); }
