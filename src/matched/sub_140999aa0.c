extern "C" void *sub_140175460(int);
struct T;
extern "C" T *sub_140992550(T *);
inline void *operator new(unsigned __int64, void *p) { return p; }
struct T { char d[0x28]; T(); void *operator new(size_t n) { return sub_140175460(n); } };
T *sub_140999aa0(void *) { return new T; }
