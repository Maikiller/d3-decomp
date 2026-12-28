__declspec(dllimport) void F(void*); void g(void*,int,const char*,int,unsigned long long); extern const char D[];
char f(void**p){if(*p!=(void*)-1) F(*p); g(p,0,D,0,0); return 1;}
