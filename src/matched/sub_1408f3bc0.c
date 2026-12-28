extern void g1(void*);
extern char D, g2, g3;
void __cdecl operator delete(void*, unsigned __int64);
struct Mem { ~Mem() noexcept(false); char pad[0x10]; };
#pragma code_seg(".text$y")
struct Arr { void* p; long long n; long long cap; __forceinline ~Arr(){ if(cap>=0) g1(p); } };
struct A { const void* vt; __forceinline ~A(){ vt=&g3; } };
struct B : A { char pad[0x18]; Mem m; Arr a; __forceinline ~B(){ vt=&g2; } };
struct C : B { char pad2[0x18]; __forceinline ~C(){} void* Del(unsigned f); };
#pragma code_seg()
void* C::Del(unsigned f){ *(const void* volatile*)&vt=&D; this->~C(); if(f&1) operator delete(this,0x60); return this; }
