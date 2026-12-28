extern "C" void *sub_140175460(int);
struct T;
extern "C" T *sub_140842e00(T *);
inline void *operator new(unsigned __int64, void *p) { return p; }
struct T { char d[0x20]; T(); void *operator new(size_t n) { return sub_140175460(n); } };
T *sub_14084c9d0(void *) { return new T; }
