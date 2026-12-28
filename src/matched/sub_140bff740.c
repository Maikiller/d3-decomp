typedef unsigned char u8; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#pragma code_seg(".aux")
struct L { L* n; L* p; __forceinline void u(){ p->n=n; n->p=p; p=this; n=this; } __forceinline ~L(){ u(); } };
struct S { u64 a,b; L x; L y; __forceinline ~S(){} };
#pragma code_seg()
extern "C" void sub_140bff740(S* s){ s->~S(); }
