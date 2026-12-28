extern "C" void *sub_140175460(int);
struct T;
extern "C" T *sub_1401b6270(T *);
inline void *operator new(unsigned __int64, void *p) { return p; }
struct T { char d[0xb8]; T(); void *operator new(size_t n) { return sub_140175460(n); } };
T *sub_1406ea560() { return new T; }
