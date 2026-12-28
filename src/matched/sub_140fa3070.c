// sub_140fa3070 (29 bytes) flags: /O2 /GS- /EHsc /TP; alvo = funclet dtor$0 de f
struct T { T(); char p[0xb8]; };
void g(void*);
T* f(int a){ char b[32]; g(b); return new T(); }
