__declspec(dllimport) int F(void*,unsigned long); char f(void**p){return F(*p,0xffffffffu)==0;}
