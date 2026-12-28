// sub_140aaf240 (31 bytes) flags: /O2 /TP /GS-
struct R { void* p; bool ok; }; void g(void*, R*);
void* sub_140aaf240(void* a) { R r; g(a, &r); return r.ok ? r.p : 0; }
