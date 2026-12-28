// flags: /O2 /GS- /TP /EHa
void c1(void*,int); struct K14057d7e0{ char a[0x20]; void* p; int n; ~K14057d7e0(); };
K14057d7e0::~K14057d7e0(){ if(n==-1){ c1(p,0); p=0; } }
