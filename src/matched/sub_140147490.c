// flags: /O2 /GS- /TP /EHa
void g(void*) throw(); struct S{ char a[40]; char* p; char b[0]; ~S(){ if(p!=b) g(p); } }; struct K140147490{ S s; ~K140147490(); };
K140147490::~K140147490(){}
