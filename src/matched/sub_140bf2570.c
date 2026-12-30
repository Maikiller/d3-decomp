extern "C" unsigned char _BitScanForward(unsigned long *, unsigned long);
#pragma intrinsic(_BitScanForward)
extern unsigned char sub_140bf2830(void *);
static __forceinline unsigned long ffs_(unsigned long m) { unsigned long i; _BitScanForward(&i, m); return i; }
struct H { char pad[0x1d8]; unsigned off[4]; char *get(unsigned long m) { return (char *)this + off[ffs_(m)]; } };
struct O { char pad[0x68]; H *h; char *get() { if (!sub_140bf2830(this)) return 0; return h->get(1); } };
char *sub_140bf2570(O *o) { return o->get(); }
