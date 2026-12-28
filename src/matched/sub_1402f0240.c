extern "C" void *sub_140175460(int);
struct T { int v; __forceinline T() : v(0) {} void *operator new(size_t n) { return sub_140175460((int)n); } };
extern "C" T *g_14166ef88;
extern "C" void sub_1402f0240() { g_14166ef88 = new T; }
