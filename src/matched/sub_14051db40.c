/* flags: /O2 /TP /GS- /EHa | alvo = o destrutor/construtor A (renomear simbolo p/ sub_14051db40) */
extern void g1(void*); extern void g2(void*); struct M { ~M(){ g2(this); } };
struct A { char pad[32]; M m; ~A(); };
A::~A(){ g1(this); }
