// flags: /O2 /TP /GS-
extern "C" const char str[]; extern "C" void* g(void*,const char*,int);
extern "C" int sub_1404bb000(void* p){ return g(p,str,0x7fffffff)==0; }
