extern "C" void *sub_140175460(int);
struct T;
extern "C" T *sub_1408613c0(T *);
inline void *operator new(unsigned __int64, void *p) { return p; }
struct T { char d[0xb0]; T(); void *operator new(size_t n) { return sub_140175460(n); } };
T *sub_140868620(void *) { return new T; }
