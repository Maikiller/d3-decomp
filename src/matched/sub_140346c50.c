// flags: /O2 /TP /GS-
extern "C" void* h(); extern "C" void a(int,void*,int,void*);
struct Q{ long long x; }; extern "C" void sub_140346c50(void* u){ Q q; a(0x1e6,&q,8,h()); }
