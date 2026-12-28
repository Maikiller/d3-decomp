/* flags: /O2 /TP /GS- /EHa | target = the destructor/constructor of A, which is sub_140b70bf0 */
extern void g1(void*); extern void g2(void*); struct B { char x; ~B(){ g2(this); } };
struct A : B { ~A(); };
A::~A(){ g1(this); }
