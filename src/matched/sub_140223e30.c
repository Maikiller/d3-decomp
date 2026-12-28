// flags: /O2 /GS- /TP /EHa
struct B{~B();}; struct M{~M(); char c;}; struct K140223e30: B { char p[728]; M m; ~K140223e30(); };
K140223e30::~K140223e30(){}
