// sub_140f8a5f0 (29 bytes) flags: /O2 /GS- /EHsc /TP; target = funclet dtor$0 of f
struct T { T(); char p[0x130]; };
void f(T** o){ new T(); }
