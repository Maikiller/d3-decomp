typedef unsigned long long u64; typedef long long i64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#pragma code_seg(".aux")
struct Mi{u64 n; void*a,*b; __forceinline Mi():n(8){b=0;a=0;} ~Mi();}; struct H{Mi i; float f; __forceinline H(){f=1.0f;} ~H();};extern void*vt[]; struct N{void*vt_; void*p; void*q_; void*q; char c; char pad[3]; char d; __forceinline N(){vt_=vt;q=0;c=0;d=0;} ~N();}; struct S{H a; H b; void*x; N m; S();};
#pragma code_seg()
S::S():x(0){} /* sub_1406b9ea0 */
