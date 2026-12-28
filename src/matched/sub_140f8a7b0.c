// sub_140f8a7b0 (29 bytes) flags: /O2 /GS- /EHsc /TP; target = funclet dtor$0 of f
struct T { T(); char p[0xc8]; };
void f(T** o){ new T(); }
