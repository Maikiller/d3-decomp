typedef void (*F)(void*,void*);
extern void** gObj;
void f(void*x){ if(gObj) ((F)(((void**)*gObj)[0x4d0/8]))(gObj,x); }
