// flags: /O2 /TP /GS-
extern "C" void* h(); extern "C" void a(int,void*,int,void*);
struct Q{ long long x; }; extern "C" void sub_14036f150(void* u){ Q q; a(0x13b,&q,8,h()); }
