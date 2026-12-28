// flags: /O2 /TP /GS- /EHa
extern "C" void d(void*);
template<class T> struct P{ T* q; long long a; long long cap; ~P(){ if(cap>=0) d(q); } }; struct sub_14053c070{ char p[0x210]; P<int> m; ~sub_14053c070(); }; sub_14053c070::~sub_14053c070(){}
