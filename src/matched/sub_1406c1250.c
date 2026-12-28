void op_delete(void*, unsigned __int64);
struct M { ~M() noexcept(false); char d[0x30]; };
struct Base { ~Base() noexcept(false); char d[0x108]; };
struct O : Base { M a; M b; };
void* sub_1406c1250(O* p, unsigned int f){ p->~O(); if(f&1) op_delete(p,0x168); return p; }
