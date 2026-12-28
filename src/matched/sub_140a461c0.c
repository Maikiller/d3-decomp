// flags: /O2 /TP /GS-
struct S{ char p[8]; int v; }; extern "C" int g(void*,void*);
extern "C" int sub_140a461c0(void* a,S* b){ int r; if(a!=b && (r=g(a,b))!=0) return r; b->v=0; return 0; }
