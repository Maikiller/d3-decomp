// sub_1407d50c0 (31 bytes) flags: /O2 /TP /GS-
struct T { int a, b; }; void g(T*);
void sub_1407d50c0(int x) { T t; t.a = 2; t.b = x; g(&t); }
