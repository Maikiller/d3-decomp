// flags: /O2 /TP /GS-
extern "C" void* h(); extern "C" void a(int,void*,int,void*);
struct Q{ long long x; }; extern "C" void sub_14027fe90(void* u){ Q q; a(0x1f4,&q,8,h()); }
