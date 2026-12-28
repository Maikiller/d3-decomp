// flags: /O2 /GS- /TP /EHa
void c1(void*,int) throw(); struct H{ char pad[0x20]; void* p; ~H(){ c1(p,0); *(void* volatile*)&p=0; *(void* volatile*)&p=0; } }; struct K14057d7b0: H { ~K14057d7b0(); };
K14057d7b0::~K14057d7b0(){}
