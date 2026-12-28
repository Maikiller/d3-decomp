// flags: /O2 /GS- /TP /EHa
void g(void*); struct A{ void* p; long long x; long long cap; ~A(){ if(cap>=0) g(p); } }; struct B{ A a; ~B(){} }; struct K1405e27a0{ long long q; B a; ~K1405e27a0(); };
K1405e27a0::~K1405e27a0(){}
