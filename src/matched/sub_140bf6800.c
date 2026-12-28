// sub_140bf6800 (30 bytes) flags: /O2 /GS- /TP
struct X { void* sub_140bf7b00(void*); };
X* sub_140b7e0f0(void*);
void* f(void* a,void* b){ X& x=*sub_140b7e0f0(a); return x.sub_140bf7b00(b); }
