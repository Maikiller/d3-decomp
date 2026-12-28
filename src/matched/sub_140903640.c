extern void *g1[];
struct D { ~D(); };
#pragma code_seg(".x")
__forceinline void *operator new(unsigned __int64, void *p) { return p; }
struct S : D { void* a; void*v1; char p0[0x10]; int c; short d; void*e; void*v2; char p1[0x10]; void*h; void*v3; char p2[0x10]; int i; void*j;
 __forceinline S() { a=0; v1=g1; c=1; d=1; e=0; v2=g1; h=0; v3=g1; i=0; j=0; } };
#pragma code_seg()
void*f(void*t){ return new(t) S; }
