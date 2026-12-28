// sub_140b2b720 (30 bytes) flags: /O2 /GS- /EHsc /TP
struct T { char p[0x20]; char q[0x10]; __int64 a; __int64 b; };
void sub_140b30290(void*);
void f(T** pp) noexcept { T* t=*pp; t->b=t->a; sub_140b30290(t->q); }
