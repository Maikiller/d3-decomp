// flags: /O2 /TP /GS-
struct S{ void* a; void* b; }; extern "C" void* g(int);
extern "C" S* sub_1408b32c0(S* s,int n){ s->a=0; s->b=g(n); return s; }
