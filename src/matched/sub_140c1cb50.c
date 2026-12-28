// flags: /O2 /TP /GS-
extern "C" void g(void*,const void*,unsigned long long);
extern "C" char* sub_140c1cb50(char* d,const void* s,unsigned long long n){ g(d,s,n); return d+n; }
