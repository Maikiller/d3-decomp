// flags: /O2 /TP /GS- /EHa
extern "C" void g1(void*); struct M{ ~M(); };
struct W{ M m; ~W(){} };
struct sub_140ed02b0{ W m; ~sub_140ed02b0(); }; sub_140ed02b0::~sub_140ed02b0(){ g1(this); }
