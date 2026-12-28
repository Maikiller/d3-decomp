typedef int (*FN)(void*);
void *f(char*p){int i=(*(FN*)(*(char**)p+0x330))(p); return *(void**)(p+(__int64)i*0x30a0+0x3370);}
