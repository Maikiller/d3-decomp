// sub_140bfae30 (30 bytes) flags: /O2 /GS- /TP
struct S { char p[0x20]; int n; };
int sub_140bfb050(S*,int*,int);
bool f(S* s,int* k){ return sub_140bfb050(s,k,(s->n-1)&*k)!=-1; }
