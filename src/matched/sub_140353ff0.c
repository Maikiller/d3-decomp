// flags: /O2 /TP /GS-
extern "C" void* h(); extern "C" void a(int,void*,int,void*);
extern "C" void sub_140353ff0(){ long long x,y; a(0xde,&y,8,h()); (void)x; }
