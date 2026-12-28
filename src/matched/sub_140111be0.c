/* flags: /O2 /TP /GS- /EHa | alvo = o destrutor/construtor A (renomear simbolo p/ sub_140111be0) */
extern void g(void*); struct M { ~M(){ g(this); } }; struct A { virtual ~A(); M m; };
A::~A(){}
