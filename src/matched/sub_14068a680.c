// flags: /O2 /GS- /TP /EHa
struct B{~B();}; struct M{~M(); char c;}; struct K14068a680: B { char p[736]; M m; ~K14068a680(); };
K14068a680::~K14068a680(){}
