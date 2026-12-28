// sub_140665240 (31 bytes) flags: /O2 /TP /GS-
struct S { void* a; void* p; unsigned char b; int d; };
void g(S*, void*, unsigned char, int, int);
void sub_140665240(S* s, int e) { g(s, s->p, s->b, s->d, e); }
