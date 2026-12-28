extern "C" void *sub_140175460(int);
struct T;
extern "C" T *sub_140843000(T *);
inline void *operator new(unsigned __int64, void *p) { return p; }
struct T { char d[0x50]; T(); void *operator new(size_t n) { return sub_140175460(n); } };
T *sub_14084cac0(void *) { return new T; }
