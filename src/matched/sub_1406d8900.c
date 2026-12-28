// flags: /O2 /TP /GS-
struct B{ char p[0x60]; void** q; }; extern "C" char g(void*,void**,void**);
extern "C" bool sub_1406d8900(void* a,B* b){ void* x; void* y; return g(*b->q,&x,&y)!=0; }
