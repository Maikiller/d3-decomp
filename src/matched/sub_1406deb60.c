// sub_1406deb60 (32 bytes) flags: /O2 /TP /GS-
struct T { int a, b; }; void g(T*);
void sub_1406deb60(T* p) { T t; t.a = p->a; t.b = p->b; g(&t); }
