__declspec(dllimport) int F(void*); char f(void**p){*(int*)((char*)p+0x28)=1; return F(*p)!=-1;}
