// flags: /O2 /TP /GS-
extern "C" void g(void*,int*,void**);
extern "C" void sub_14043c430(int a, void* b, void** c){ g(*c,&a,&b); }
