void operator delete(void*, unsigned long long);
#pragma code_seg(".aux")
struct B { virtual __forceinline ~B() {} };
struct S : B { long long x; virtual __forceinline ~S() {} void* del(unsigned f); };
#pragma code_seg()
void* S::del(unsigned f) { this->S::~S(); if (f & 1) operator delete(this, 16); return this; }
