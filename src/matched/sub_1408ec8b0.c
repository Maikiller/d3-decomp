extern "C" void *sub_140175460(int);
struct T;
extern "C" T *sub_1408e8f10(T *);
inline void *operator new(unsigned __int64, void *p) { return p; }
struct T { char d[0x70]; T(); void *operator new(size_t n) { return sub_140175460(n); } };
T *sub_1408ec8b0(void *) { return new T; }
