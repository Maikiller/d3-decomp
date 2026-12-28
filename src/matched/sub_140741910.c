struct K { int v[4]; };
struct S { char p[0x194]; K k; };
void f(S* s, const K* k){ if (k->v[0] == -1) s->k = *k; }
