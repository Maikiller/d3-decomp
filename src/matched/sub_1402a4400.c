/* flags: /O2 /TP /GS- /EHa | alvo = o destrutor/construtor A (renomear simbolo p/ sub_1402a4400) */
extern void fr(void*) throw(); struct M { void *p; char pad[8]; __int64 cap; ~M(){ if(cap>=0) fr(p); } };
struct A { char pad[40]; M m; ~A(); };
A::~A(){}
