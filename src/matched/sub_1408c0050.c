extern void *vt_1410df4a0[];
void operator delete(void *, unsigned long long);
struct __declspec(code_seg(".zzz")) B0 { __forceinline ~B0() { v = vt_1410df4a0; } void *v; };
struct __declspec(code_seg(".zzz")) B : B0 { __forceinline ~B() {} };
extern "C" void *sub_1408c0050(B *s, unsigned int fl) { s->~B(); if (fl & 1) operator delete(s, 0x18); return s; }
