// flags: /O2 /TP /GS-
extern "C" void a(void*); extern "C" void b(void*); extern "C" void c(void*,int);
extern "C" void sub_1406dd9d0(void* p){ a(p); b(p); c(p,0); }
