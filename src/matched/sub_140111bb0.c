/* flags: /O2 /TP /GS- /EHa | target = the destructor/constructor of A, which is sub_140111bb0 */
extern void g(void*); struct M { ~M(){ g(this); } }; struct A { virtual ~A(); M m; };
A::~A(){}
