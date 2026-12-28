// sub_1406e7fc0 (30 bytes) flags: /O2 /GS- /TP
struct S { int a; int b; };
void sub_1406e92b0(S*);
S* f(S* p){ p->b=0; sub_1406e92b0(p); return p; }
