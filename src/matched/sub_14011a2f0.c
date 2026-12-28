// flags: /O2 /TP /GS- /EHa
struct X{ char c[0x48]; }; template<class T> struct P{ T* o; ~P(){ if(o) delete o; } }; struct sub_14011a2f0{ void* a; P<X> u; ~sub_14011a2f0(); }; sub_14011a2f0::~sub_14011a2f0(){}
