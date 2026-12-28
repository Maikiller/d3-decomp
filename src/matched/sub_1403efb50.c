// sub_1403efb50 (31 bytes) flags: /O2 /GS- /TP
struct S { void* a; void* b; };
void sub_1403efba0(void*);
void f(S* s){ sub_1403efba0(s->a); sub_1403efba0(s->b); }
