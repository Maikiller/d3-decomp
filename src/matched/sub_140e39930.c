// flags: /O2 /TP /GS- /EHa
struct X{ char c[0xb0]; }; template<class T> struct P{ T* o; ~P(){ if(o) delete o; } }; struct sub_140e39930{ void* a; P<X> u; ~sub_140e39930(); }; sub_140e39930::~sub_140e39930(){}
