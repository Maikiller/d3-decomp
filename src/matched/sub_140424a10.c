typedef unsigned __int64 u64;
extern "C" void *sub_140175460(u64);
extern "C" void sub_140175470(void *, u64);
struct sub_1404247e0 { char c[0x7d0]; sub_1404247e0(); void *operator new(u64 n) { return sub_140175460(n); } void operator delete(void *p, u64 n) { sub_140175470(p, n); } };
extern sub_1404247e0 *g_1416c5bb0;
void sub_140424a10() { g_1416c5bb0 = new sub_1404247e0; }
