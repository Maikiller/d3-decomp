extern "C" void *sub_140175460(int);
struct T;
extern "C" T *sub_14094fef0(T *);
inline void *operator new(unsigned __int64, void *p) { return p; }
struct T { char d[0x40]; T(); void *operator new(size_t n) { return sub_140175460(n); } };
T *sub_140952610(void *) { return new T; }
