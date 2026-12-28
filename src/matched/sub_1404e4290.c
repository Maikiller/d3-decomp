typedef void (*FN)(void*,int,int,int,int);
void f(char*p){*(int*)(p+0x2c)|=8; (*(FN*)(*(char**)p+0x118))(p,0,0,0,-1);}
