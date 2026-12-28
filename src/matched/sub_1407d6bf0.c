void op_delete(void*, unsigned __int64);
struct Base { ~Base() noexcept(false); char d[0x20]; };
struct O : Base { __forceinline ~O() noexcept(false) {} };
void* sub_1407d6bf0(O* p, unsigned int f){ p->~O(); if(f&1) op_delete(p,0x30); return p; }
