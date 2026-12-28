typedef int (*FN)(void*);
void f(char*p,int b){*(int*)(p+0x1e4)=(*(FN*)(*(char**)p+0x78))(p)+b;}
