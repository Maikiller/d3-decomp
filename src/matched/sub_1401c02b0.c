void op_delete(void*, unsigned __int64);
extern void* vt_140fe6110;
struct M { ~M() noexcept(false); char d[0x20]; };
struct O { void* vt; char p[0x10]; M a; M b; __forceinline ~O() noexcept(false) { vt=&vt_140fe6110; } };
void* sub_1401c02b0(O* p, unsigned int f){ p->~O(); if(f&1) op_delete(p,0xb0); return p; }
