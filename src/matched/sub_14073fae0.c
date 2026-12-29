extern "C" unsigned g_141707b10;
extern "C" __declspec(dllimport) void *g_140fc18f0(unsigned);
extern "C" void *sub_1401c47b0(void *, unsigned);
extern "C" void sub_14073fac0(void *);
static __forceinline void **get() { return *(void ***)(**(char ***)g_140fc18f0(g_141707b10) + 0x198); }
static __forceinline void *find(unsigned id) { if (id == 0xffffffff) return 0; void **obj = get(); if (!obj) return 0; return sub_1401c47b0(*obj, id); }
extern "C" void sub_14073fae0(unsigned id) { sub_14073fac0(find(id)); }
