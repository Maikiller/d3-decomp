// flags: /O2 /TP /GS-
extern "C" void g(void*);
struct S{ void* a; void* b; void* c; };
extern "C" S* sub_1406ac280(S* s){ s->a=0; s->b=0; s->c=0; g(s); return s; }
