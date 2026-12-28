// sub_140160a40 (30 bytes) flags: /O2 /GS- /TP
struct X { void* sub_14015fef0(void*); };
X* sub_14014f750();
void* f(void* a){ X& x=*sub_14014f750(); return x.sub_14015fef0(a); }
