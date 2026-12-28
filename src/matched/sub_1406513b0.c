// flags: /O2 /TP /GS- /EHa
struct M{~M(); char p[8];}; struct N{ M m; ~N(){} }; struct L{ char z[0x10]; N n; };
struct W0: L{ };
struct W1{ W0 m; };
struct W2{ W1 m; };
struct sub_1406513b0: W2{ ~sub_1406513b0(); }; sub_1406513b0::~sub_1406513b0(){}
