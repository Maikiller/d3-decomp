// sub_1406888a0 (30 bytes) flags: /O2 /GS- /TP
struct S { char p[8]; char q[0x28]; int x30; };
void sub_1406a3330(S*,void*,int,int,void*);
void f(S* s,int b,void* c){ sub_1406a3330(s,s->q,s->x30,b,c); }
