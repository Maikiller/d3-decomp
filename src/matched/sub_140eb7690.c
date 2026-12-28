/* flags: /O2 /TP /GS- /EHa | alvo = o destrutor/construtor A (renomear simbolo p/ sub_140eb7690) */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
__declspec(dllimport) void fr(void*); struct M { void *p; ~M(){ fr(p); p=0; } }; struct A { M m; ~A(); };
A::~A(){ }
