typedef unsigned __int64 u64;
extern "C" __declspec(dllimport) void __declspec(noreturn) __cdecl _invalid_parameter_noinfo_noreturn(void);
void operator delete(void*,u64);
#pragma code_seg(".zz")
__forceinline void adj(void *&q, u64 &n){ n+=0x27; const u64 c=((const u64*)q)[-1]; const u64 s=(u64)q-c; if(!(s>=8 && s<=39)) _invalid_parameter_noinfo_noreturn(); q=(void*)c; }
__forceinline void dealloc(u64 n, void *q){ if(n>=0x1000) adj(q,n); operator delete(q,n); }
struct Str { union { char *p; char buf[16]; }; u64 size; u64 cap;
 __forceinline ~Str(){ if(cap>15) dealloc(cap+1,p); size=0; cap=15; buf[0]=0; } };
struct B { virtual ~B(); char pad[0x58]; };
#pragma code_seg()
struct D : B { Str s; char pad2[0x10]; D(); __forceinline virtual ~D() = default; };
#pragma code_seg(".zz")
D::D(){}
