// flags: /O2 /TP /GS- /EHa
struct X{ char c[0x30]; }; template<class T> struct P{ T* o; ~P(){ if(o) delete o; } }; struct sub_14012e440{ void* a; P<X> u; ~sub_14012e440(); }; sub_14012e440::~sub_14012e440(){}
