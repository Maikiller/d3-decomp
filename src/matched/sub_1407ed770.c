// flags: /O2 /TP /GS-
extern "C" void g(void*,int,void*,void*,int);
extern "C" void sub_1407ed770(void* p,int n,void* a,void* b){ g(p,1<<n,a,b,0); }
