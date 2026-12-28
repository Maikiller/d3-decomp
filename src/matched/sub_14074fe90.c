extern "C" void *sub_140175460(int);
struct T;
extern "C" T *sub_1407480e0(T *);
inline void *operator new(unsigned __int64, void *p) { return p; }
struct T { char d[0xf0]; T(); void *operator new(size_t n) { return sub_140175460(n); } };
T *sub_14074fe90(void *) { return new T; }
