/* flags: /O2 /TP /GS- /EHa | target = the destructor/constructor of A, which is sub_1402da020 */
typedef __int64 I; typedef unsigned char B; typedef unsigned short W;
struct M { ~M(); }; struct A { M a; char p[0x17]; M b; ~A(); };
A::~A(){}
