// sub_140f88740 (29 bytes) flags: /O2 /GS- /EHsc /TP; alvo = funclet dtor$0 de f
struct T { T(); char p[0x98]; };
void f(T** o){ new T(); }
