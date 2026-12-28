// sub_1403e6740 (30 bytes) flags: /O2 /GS- /TP
struct S { __int64 a; int x; };
void sub_1401cfa80(S*);
S* f(S* p){ sub_1401cfa80(p); p->x=0; return p; }
