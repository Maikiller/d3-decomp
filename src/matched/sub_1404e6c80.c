// sub_1404e6c80 (30 bytes) flags: /O2 /GS- /TP
struct S { void* v; char p[0x18]; void* f20; char q[8]; int f30; };
void* sub_140ead1e0();
void f(S* s,int a,void* b){ s->f30=a; s->v=b; s->f20=sub_140ead1e0(); }
