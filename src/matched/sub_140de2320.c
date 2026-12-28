// flags: /O2 /TP /GS-
struct S{ char p[0x148]; void* q; }; extern "C" char g(void*);
extern "C" void sub_140de2320(S* s){ while(g(s->q)){} }
