// flags: /O2 /GS- /TP /EHa
void g(void*) throw(); struct S{ long long x; char* p; char b[8]; ~S(){ if(p!=b) g(p); } }; struct K14011a520{ S s; ~K14011a520(); };
K14011a520::~K14011a520(){}
