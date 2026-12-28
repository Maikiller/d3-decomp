// flags: /O2 /GS- /TP /EHa
void g(void*); struct A{ long long y; void* p; long long x; long long cap; ~A(){ if(cap>=0) g(p); } }; struct B{ A a; ~B(){} }; struct K1402c11c0{ long long q; B a; ~K1402c11c0(); };
K1402c11c0::~K1402c11c0(){}
