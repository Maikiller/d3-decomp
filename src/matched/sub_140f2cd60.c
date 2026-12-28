extern "C" void *sub_140175460(int);
struct T;
extern "C" T *sub_140f2b1b0(T *);
inline void *operator new(unsigned __int64, void *p) { return p; }
struct T { char d[0x48]; T(); void *operator new(size_t n) { return sub_140175460(n); } };
T *sub_140f2cd60(void *) { return new T; }
