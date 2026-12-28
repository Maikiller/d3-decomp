// flags: /O2 /TP /GS- /EHa
struct X{ char c[0x80]; }; template<class T> struct P{ T* o; ~P(){ if(o) delete o; } }; struct sub_14012e560{ void* a; P<X> u; ~sub_14012e560(); }; sub_14012e560::~sub_14012e560(){}
