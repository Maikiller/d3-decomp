// flags: /O2 /TP /GS-
extern "C" void* h(); extern "C" void a(int,void*,int,void*);
struct Q{ long long x; }; extern "C" void sub_1403e76e0(void* u){ Q q; a(0x132,&q,8,h()); }
