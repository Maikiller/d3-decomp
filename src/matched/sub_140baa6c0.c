// sub_140baa6c0 (30 bytes) flags: /O2 /GS- /TP
struct S { char p[0x20]; int n; };
int sub_140b86a60(S*,int*,int);
bool f(S* s,int* k){ return sub_140b86a60(s,k,(s->n-1)&*k)!=-1; }
