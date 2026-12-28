typedef void (*FN)(void*);
void f(char*p){void*o=*(void**)(p+0x4c8); (*(FN*)(*(char**)o+0x1e0))(o);}
