// flags: /O2 /TP /GS- /EHa
extern "C" void g1(void*); struct M{ ~M(); };
struct W{ M m; ~W(){} };
struct sub_140a93680{ W m; ~sub_140a93680(); }; sub_140a93680::~sub_140a93680(){ g1(this); }
