void op_delete(void*, unsigned __int64);
void sub_140175be0(void*);
void sub_140de2db0(void*);
struct B { ~B() noexcept(false); char d[0xc0]; };
struct A { void* a; __int64 n; __int64 cap; __forceinline ~A() noexcept(false){ if(cap>=0){ sub_140175be0(a); a=0; } } };
struct O : B { A m; __forceinline ~O() noexcept(false) {} };
void* sub_1406c5560(O* p, unsigned int f){ p->~O(); if(f&1) op_delete(p,0xd8); return p; }
