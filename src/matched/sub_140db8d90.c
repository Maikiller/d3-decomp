// flags: /O2 /TP /GS-
struct S{ void* a; void* b; void* c; char m; }; extern "C" void g(void*);
extern "C" void sub_140db8d90(S* s){ g(&s->m); s->c=0; s->a=0; s->b=0; }
