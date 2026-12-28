/* flags: /O2 /TP /GS- /EHa | target = the destructor/constructor of A, which is sub_140172ce0 */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
extern void g(void*); struct M { ~M(){ g(this); } }; struct Z { I x; ~Z(){ x=0; } }; struct A { Z z; I pad; M m; ~A(); };
A::~A(){ }
