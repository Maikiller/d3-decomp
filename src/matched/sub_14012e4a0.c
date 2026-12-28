// flags: /O2 /TP /GS- /EHa
struct X{ char c[0x28]; }; template<class T> struct P{ T* o; ~P(){ if(o) delete o; } }; struct sub_14012e4a0{ void* a; P<X> u; ~sub_14012e4a0(); }; sub_14012e4a0::~sub_14012e4a0(){}
