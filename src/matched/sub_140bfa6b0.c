typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
struct E { u32 off,size,x; };
#pragma code_seg(".aux")
static __forceinline u32 en(const E& e){ return e.off+e.size; }
#pragma code_seg()
struct S { E* p; u64 n; };
u32 sub_140bfa6b0(S* s){ if(!s->n) return 0; return en(s->p[s->n-1]); }
