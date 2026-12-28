// flags: /O2 /TP /GS-
struct X{char p[0xd8]; int v;}; struct S{ char p[0x290]; void* q; }; extern "C" X* g(S*);
extern "C" int sub_1407760a0(S* s){ if(!s->q) return 0; return g(s)->v; }
