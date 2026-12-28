// sub_140f8c900 (29 bytes) flags: /O2 /GS- /EHsc /TP; target = funclet dtor$0 of f
struct T { T(); char p[0x70]; };
void g(void*);
T* f(int a){ char b[32]; g(b); return new T(); }
