// sub_14031f780 (32 bytes) flags: /O2 /TP /GS-
struct S { void* p; int a; int b; }; void g(void*, int, int, int, void*);
void sub_14031f780(S* s, int* b, void* c) { g(s->p, s->a, s->b, *b, c); }
