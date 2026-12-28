extern "C" void *sub_140175460(int);
struct T;
extern "C" T *sub_140934a10(T *);
inline void *operator new(unsigned __int64, void *p) { return p; }
struct T { char d[0x28]; T(); void *operator new(size_t n) { return sub_140175460(n); } };
T *sub_140948050(void *) { return new T; }
