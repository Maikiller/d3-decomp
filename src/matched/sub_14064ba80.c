// flags: /O2 /TP /GS-
extern "C" void g(void*,void*,void*,int*);
extern "C" void sub_14064ba80(void* a,void* b,int c,void* d){ g(d,a,b,&c); }
