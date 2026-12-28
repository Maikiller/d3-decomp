void g(void*); struct A{ long long y; void* p; long long x; long long cap; ~A(){ if(cap>=0) g(p); } }; struct B{ A a; ~B(){} }; struct K140e25720{ long long q; B a; ~K140e25720(); };
K140e25720::~K140e25720(){}
