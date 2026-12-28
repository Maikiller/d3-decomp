// sub_140f8ade0 (29 bytes) flags: /O2 /GS- /EHsc /TP; target = funclet dtor$0 of f
struct T { T(); char p[0x38]; };
void g(void*);
T* f(int a){ char b[32]; g(b); return new T(); }
