typedef unsigned __int64 u64;
void* operator new(u64);
struct T { char pad[0x2a0]; T(void*); };
T *f(void *x){ return new T(x); }
