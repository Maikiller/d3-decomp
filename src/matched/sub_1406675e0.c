// flags: /O2 /GS- /TP /EHa
struct B{~B();}; struct M{~M(); char c;}; struct K1406675e0: B { char p[728]; M m; ~K1406675e0(); };
K1406675e0::~K1406675e0(){}
