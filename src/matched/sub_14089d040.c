extern "C" void *sub_140175460(int);
struct T;
extern "C" T *sub_14089c020(T *);
inline void *operator new(unsigned __int64, void *p) { return p; }
struct T { char d[0x28]; T(); void *operator new(size_t n) { return sub_140175460(n); } };
T *sub_14089d040(void *) { return new T; }
