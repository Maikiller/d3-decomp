// sub_140f92280 (29 bytes) flags: /O2 /GS- /EHsc /TP; alvo = funclet dtor$0 de f
struct T { T(); char p[0x2a0]; };
void f(T** o){ new T(); }
