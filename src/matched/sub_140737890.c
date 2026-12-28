// sub_140737890 (30 bytes) flags: /O2 /GS- /TP
struct S { char p[0x130]; int x; };
int sub_14077ae20(int,int);
unsigned f(S* s){ return (unsigned)~sub_14077ae20(s->x,-2697) >> 31; }
