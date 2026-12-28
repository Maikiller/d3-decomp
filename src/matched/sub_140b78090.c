// flags: /O2 /GS- /TP /EHa
struct B{~B();}; struct M{~M(); char c;}; struct K140b78090: B { char p[152]; M m; ~K140b78090(); };
K140b78090::~K140b78090(){}
