/* flags: /O2 /TP /GS- /EHa | alvo = o destrutor/construtor A (renomear simbolo p/ sub_1402da020) */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
struct M { ~M(); }; struct A { M a; char p[0x17]; M b; ~A(); };
A::~A(){}
