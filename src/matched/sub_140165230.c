// flags: /O2 /TP /GS- /EHa
struct X{ char c[0x60]; }; template<class T> struct P{ T* o; ~P(){ if(o) delete o; } }; struct sub_140165230{ void* a; P<X> u; ~sub_140165230(); }; sub_140165230::~sub_140165230(){}
