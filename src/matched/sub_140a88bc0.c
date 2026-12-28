// sub_140a88bc0 (29 bytes) flags: /O2 /TP /GS-
struct E {}; void g(void*, void*, void*, E);
void* sub_140a88bc0(void* a, void* b, void* c) { E e; g(a, b, c, e); return a; }
