__declspec(dllimport) void F(void*,int);
extern void *g;
void f(void){F(g,6);}
