/* flags: /O2 /TP /GS- /EHa | alvo = o destrutor/construtor A (renomear simbolo p/ sub_140b70bf0) */
extern void g1(void*); extern void g2(void*); struct B { char x; ~B(){ g2(this); } };
struct A : B { ~A(); };
A::~A(){ g1(this); }
