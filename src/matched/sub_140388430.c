typedef void (*FN)(void*,int,unsigned);
void f(char*p,unsigned b){void*o=*(void**)(p+0x4c8); (*(FN*)(*(char**)o+0x1c8))(o,0xf,b);}
