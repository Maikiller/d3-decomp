// sub_140665280 (30 bytes) flags: /O2 /GS- /TP
struct S { char p[8]; char q[0x28]; int x30; };
void sub_14067e7e0(S*,void*,int,int,void*);
void f(S* s,int b,void* c){ sub_14067e7e0(s,s->q,s->x30,b,c); }
