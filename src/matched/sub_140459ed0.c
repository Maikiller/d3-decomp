extern void *vt_140fea770[];
void operator delete(void *, unsigned long long);
struct __declspec(code_seg(".zzz")) B0 { __forceinline ~B0() { v = vt_140fea770; } void *v; };
struct __declspec(code_seg(".zzz")) B : B0 { __forceinline ~B() {} };
extern "C" void *sub_140459ed0(B *s, unsigned int fl) { s->~B(); if (fl & 1) operator delete(s, 0x10); return s; }
