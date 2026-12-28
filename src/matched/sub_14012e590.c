// flags: /O2 /TP /GS- /EHa
struct X{ char c[0x70]; }; template<class T> struct P{ T* o; ~P(){ if(o) delete o; } }; struct sub_14012e590{ void* a; P<X> u; ~sub_14012e590(); }; sub_14012e590::~sub_14012e590(){}
