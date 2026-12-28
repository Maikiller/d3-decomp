/* flags: /O2 /TP /GS- /EHa | alvo = o destrutor/construtor A (renomear simbolo p/ sub_140c03140) */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern void g1(void*); struct M { ~M(); }; struct A { char p[0x18]; M m; ~A(); };
A::~A(){ g1(this); }
