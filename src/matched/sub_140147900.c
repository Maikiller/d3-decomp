// flags: /O2 /GS- /TP /EHa
void g(void*) throw(); struct S{ char a[24]; char* p; char b[0]; ~S(){ if(p!=b) g(p); } }; struct K140147900{ S s; ~K140147900(); };
K140147900::~K140147900(){}
