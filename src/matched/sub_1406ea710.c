extern "C" void *sub_140175460(int);
struct T;
extern "C" T *sub_1407009d0(T *);
inline void *operator new(unsigned __int64, void *p) { return p; }
struct T { char d[0xa8]; T(); void *operator new(size_t n) { return sub_140175460(n); } };
T *sub_1406ea710() { return new T; }
