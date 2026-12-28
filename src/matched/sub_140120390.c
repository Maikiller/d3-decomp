__declspec(dllimport) void F(void*,unsigned);
void f(void**p){F(*p,0xffffffff);}
