// flags: /O2 /TP /GS- /EHa
struct X{ char c[0x88]; }; template<class T> struct P{ T* o; ~P(){ if(o) delete o; } }; struct sub_14012e500{ void* a; P<X> u; ~sub_14012e500(); }; sub_14012e500::~sub_14012e500(){}
