// flags: /O2 /GS- /TP /EHa
struct B{~B();}; struct M{~M(); char c;}; struct K14020be60: B { char p[720]; M m; ~K14020be60(); };
K14020be60::~K14020be60(){}
