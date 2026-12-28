/* flags: /O2 /TP /GS- /EHa | target = the destructor/constructor of A, which is sub_1402a2a80 */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
struct K { ~K(); }; struct Bx { char p[0x98]; K c; ~Bx(){} }; struct A { char p[8]; Bx b; ~A(); };
A::~A(){}
