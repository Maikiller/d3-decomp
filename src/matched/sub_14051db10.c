/* flags: /O2 /TP /GS- /EHa | target = the destructor/constructor of A, which is sub_14051db10 */
extern void g1(void*); extern void g2(void*); struct M { ~M(){ g2(this); } };
struct A { char pad[32]; M m; ~A(); };
A::~A(){ g1(this); }
