// sub_140fb5130 (29 bytes) flags: /O2 /GS- /EHsc /TP; target = funclet dtor$0 of f
struct T { T(); char p[0x88]; };
void g(void*);
T* f(int a){ char b[32]; g(b); return new T(); }
