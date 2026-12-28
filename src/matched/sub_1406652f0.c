// sub_1406652f0 (30 bytes) flags: /O2 /GS- /TP
struct S { char p[8]; int i8; unsigned char bc; };
void sub_14067ddc0(S*,int,unsigned char,int,void*);
void f(S* s,int b,void* c){ sub_14067ddc0(s,s->i8,s->bc,b,c); }
