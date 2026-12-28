// flags: /O2 /TP /GS-
extern "C" void g(void*,int*,int*,void*);
extern "C" void sub_140df16a0(int a,int b,void* c,void** d){ g(*d,&a,&b,c); }
