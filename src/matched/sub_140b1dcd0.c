/* flags: /O2 /TP /GS- /EHa | alvo = o destrutor/construtor A (renomear simbolo p/ sub_140b1dcd0) */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern "C" void fr(void*); struct M { void *p; char pad[8]; I cap; ~M(){ if(cap>=0) fr(p); } };
struct N { M m; }; struct A { N m; ~A(); };
A::~A(){}
