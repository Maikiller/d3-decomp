// flags: /O2 /TP /GS- /EHa
extern "C" void g1(void*); struct M{ ~M(); };
struct W{ M m; ~W(){} };
struct sub_140ed0280{ W m; ~sub_140ed0280(); }; sub_140ed0280::~sub_140ed0280(){ g1(this); }
