// sub_140f87ac0 (29 bytes) flags: /O2 /GS- /EHsc /TP; target = funclet dtor$0 of f
struct T { T(); char p[0x78]; };
void f(T** o){ new T(); }
