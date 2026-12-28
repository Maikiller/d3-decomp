// sub_1407f1520 (32 bytes) flags: /O2 /TP /GS-
struct S { int a, b; }; int g(int, void*);
void sub_1407f1520(S* s, int a, void* b) { s->a = a; s->b = g(a, b); }
